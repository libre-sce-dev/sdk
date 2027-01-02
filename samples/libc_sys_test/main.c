/* Copyright (C) 2026 John Törnblom

This program is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 3, or (at your option) any
later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; see the file COPYING. If not, see
<http://www.gnu.org/licenses/>.  */

// Tests the parts of libc that talk to the kernel: the network, files, memory,
// processes and signals. The name of each test is written before it runs, so if
// this crashes, the last line tells where. A test that hangs is ended after a
// minute. Pass the name of a host to look up, or example.com is used.

#include <dirent.h>
#include <errno.h>
#include <execinfo.h>
#include <fcntl.h>
#include <ftw.h>
#include <glob.h>
#include <ifaddrs.h>
#include <netdb.h>
#include <poll.h>
#include <pthread.h>
#include <pthread_np.h>
#include <sched.h>
#include <semaphore.h>
#include <setjmp.h>
#include <signal.h>
#include <spawn.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <threads.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

#include <arpa/inet.h>
#include <arpa/nameser.h>
#include <net/if.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <resolv.h>
#include <sys/event.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/select.h>
#include <sys/sem.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/time.h>
#include <sys/uio.h>
#include <sys/un.h>
#include <sys/utsname.h>
#include <sys/wait.h>

#define TIMEOUT_MS 5000
#define NB_FILES   3000
#define TCP_SIZE   (4 * 1024 * 1024)

extern char **environ;

static const char *dns_host = "example.com";
static char dir[512];
static int failed;
static _Atomic int test_number;


static void __attribute__((format(printf, 1, 2)))
print(const char *fmt, ...) {
  char buf[512];
  va_list ap;

  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  write(STDOUT_FILENO, buf, strlen(buf));
}


static void
run(const char *name, int (*test)(void)) {
  int line;
  int err;

  test_number++;
  print("test %s ... ", name);
  errno = 0;
  if((line=test())) {
    err = errno;
    print("FAILED at line %d, errno %d (%s)\n", line, err, strerror(err));
    failed++;
  } else {
    print("ok\n");
  }
}

#define CHECK(cond) do { if(!(cond)) { return __LINE__; } } while(0)


// Runs with all signals blocked, so that the tests of signals get them.
static void*
watchdog(void *arg) {
  int last = 0;

  for(int seconds=0; seconds<60; seconds++) {
    if(last != test_number) {
      last = test_number;
      seconds = 0;
    }
    sleep(1);
  }
  print("HANGS, giving up\n");
  _exit(EXIT_FAILURE);
}


static long
now_ms(void) {
  struct timespec ts;

  clock_gettime(CLOCK_MONOTONIC, &ts);

  return ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}


static int
wait_fd(int fd, short events) {
  struct pollfd pfd = {.fd = fd, .events = events};

  return poll(&pfd, 1, TIMEOUT_MS) == 1 ? pfd.revents : 0;
}


static void
set_loopback(struct sockaddr_in *sin, int port) {
  memset(sin, 0, sizeof(*sin));
  sin->sin_len = sizeof(*sin);
  sin->sin_family = AF_INET;
  sin->sin_port = port;
  sin->sin_addr.s_addr = htonl(INADDR_LOOPBACK);
}


// Bind a socket to a free port of the loopback interface.
static int
bind_loopback(int type, struct sockaddr_in *sin) {
  socklen_t len = sizeof(*sin);
  int fd;

  set_loopback(sin, 0);
  if((fd=socket(AF_INET, type | SOCK_CLOEXEC, 0)) < 0) {
    return -1;
  }
  if(bind(fd, (struct sockaddr*)sin, sizeof(*sin)) ||
     getsockname(fd, (struct sockaddr*)sin, &len)) {
    close(fd);
    return -1;
  }

  return fd;
}


static int
test_interfaces(void) {
  struct ifaddrs *ifaddrs;
  char name[IF_NAMESIZE];
  char addr[64];
  unsigned int index;
  unsigned int loopback = 0;
  int found = 0;

  CHECK(!getifaddrs(&ifaddrs));
  for(struct ifaddrs *ifa=ifaddrs; ifa; ifa=ifa->ifa_next) {
    if(!ifa->ifa_addr || ifa->ifa_addr->sa_family != AF_INET) {
      continue;
    }
    CHECK(!getnameinfo(ifa->ifa_addr, sizeof(struct sockaddr_in), addr,
                       sizeof(addr), 0, 0, NI_NUMERICHOST));
    CHECK((index=if_nametoindex(ifa->ifa_name)));
    CHECK(if_indextoname(index, name));
    CHECK(!strcmp(name, ifa->ifa_name));
    print("%s %s, ", name, addr);
    if(((struct sockaddr_in*)ifa->ifa_addr)->sin_addr.s_addr ==
       htonl(INADDR_LOOPBACK)) {
      loopback = index;
    }
    found++;
  }
  CHECK(found);
  CHECK(loopback);
  for(struct ifaddrs *ifa=ifaddrs; ifa; ifa=ifa->ifa_next) {
    if(ifa->ifa_addr && ifa->ifa_addr->sa_family == AF_LINK) {
      struct if_data *data = ifa->ifa_data;

      print("%s MTU %d, ", ifa->ifa_name, (int)data->ifi_mtu);
      CHECK(data->ifi_mtu >= 576 && data->ifi_mtu <= 65536);
    }
  }
  freeifaddrs(ifaddrs);

  return 0;
}


static void*
tcp_client(void *arg) {
  struct sockaddr_in *sin = arg;
  char *buf = malloc(TCP_SIZE);
  size_t sent = 0;
  ssize_t n;
  int fd;

  if(!buf || (fd=socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    return (void*)__LINE__;
  }
  if(connect(fd, (struct sockaddr*)sin, sizeof(*sin))) {
    return (void*)__LINE__;
  }
  for(size_t i=0; i<TCP_SIZE; i++) {
    buf[i] = i * 7 + i / 1000;
  }
  while(sent < TCP_SIZE) {
    if((n=send(fd, buf + sent, TCP_SIZE - sent, 0)) <= 0) {
      return (void*)__LINE__;
    }
    sent += n;
  }
  if(shutdown(fd, SHUT_WR)) {
    return (void*)__LINE__;
  }
  // the other side answers once it has everything
  if(!wait_fd(fd, POLLIN) || recv(fd, buf, 2, MSG_WAITALL) != 2 ||
     memcmp(buf, "ok", 2)) {
    return (void*)__LINE__;
  }
  close(fd);
  free(buf);

  return 0;
}


static int
test_tcp(void) {
  struct sockaddr_in sin, peer;
  socklen_t len = sizeof(peer);
  pthread_t thread;
  size_t total = 0;
  char buf[5000];
  ssize_t n;
  void *ret;
  int on = 1;
  int server;
  int fd;

  CHECK((server=bind_loopback(SOCK_STREAM, &sin)) >= 0);
  CHECK(fcntl(server, F_GETFD) & FD_CLOEXEC);
  CHECK(!listen(server, 5));
  CHECK(!pthread_create(&thread, 0, tcp_client, &sin));
  CHECK(wait_fd(server, POLLIN));
  CHECK((fd=accept4(server, (struct sockaddr*)&peer, &len,
                    SOCK_CLOEXEC | SOCK_NONBLOCK)) >= 0);
  CHECK(len == sizeof(peer) && peer.sin_family == AF_INET);
  CHECK(peer.sin_addr.s_addr == htonl(INADDR_LOOPBACK));
  CHECK(fcntl(fd, F_GETFD) & FD_CLOEXEC);
  CHECK(fcntl(fd, F_GETFL) & O_NONBLOCK);
  CHECK(!setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &on, sizeof(on)));

  for(;;) {
    if((n=recv(fd, buf, sizeof(buf), 0)) < 0) {
      CHECK(errno == EAGAIN);
      CHECK(wait_fd(fd, POLLIN));
      continue;
    }
    if(!n) {
      break;
    }
    for(ssize_t i=0; i<n; i++, total++) {
      CHECK(buf[i] == (char)(total * 7 + total / 1000));
    }
  }
  CHECK(total == TCP_SIZE);
  CHECK(send(fd, "ok", 2, 0) == 2);
  CHECK(!pthread_join(thread, &ret));
  if(ret) {
    return (int)(long)ret;
  }
  CHECK(!close(fd));
  CHECK(!close(server));

  return 0;
}


static int
test_connect(void) {
  struct sockaddr_in sin;
  socklen_t len = sizeof(int);
  struct timeval tv = {.tv_sec = TIMEOUT_MS / 1000};
  fd_set wfds;
  int server;
  int err;
  int fd;

  // one that is accepted, without waiting in connect()
  CHECK((server=bind_loopback(SOCK_STREAM, &sin)) >= 0);
  CHECK(!listen(server, 5));
  CHECK((fd=socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0)) >= 0);
  CHECK(!connect(fd, (struct sockaddr*)&sin, sizeof(sin)) ||
        errno == EINPROGRESS);
  FD_ZERO(&wfds);
  FD_SET(fd, &wfds);
  CHECK(select(fd + 1, 0, &wfds, 0, &tv) == 1);
  CHECK(FD_ISSET(fd, &wfds));
  CHECK(!getsockopt(fd, SOL_SOCKET, SO_ERROR, &err, &len));
  CHECK(!err);
  CHECK(!close(fd));
  CHECK(!close(server));

  // and one to the same port, where nothing listens anymore
  CHECK((fd=socket(AF_INET, SOCK_STREAM, 0)) >= 0);
  CHECK(connect(fd, (struct sockaddr*)&sin, sizeof(sin)) == -1);
  CHECK(errno == ECONNREFUSED);
  CHECK(!close(fd));

  return 0;
}


static int
test_udp(void) {
  struct timeval tv = {.tv_usec = 200000};
  struct sockaddr_in a, b, from;
  socklen_t len = sizeof(from);
  char buf[100];
  long start;
  int fda, fdb;

  CHECK((fda=bind_loopback(SOCK_DGRAM, &a)) >= 0);
  CHECK((fdb=bind_loopback(SOCK_DGRAM, &b)) >= 0);
  CHECK(sendto(fda, "hello", 5, 0, (struct sockaddr*)&b, sizeof(b)) == 5);
  CHECK(wait_fd(fdb, POLLIN));

  // an empty buffer still tells who the sender is
  memset(&from, 0, sizeof(from));
  CHECK(!recvfrom(fdb, buf, 0, MSG_PEEK, (struct sockaddr*)&from, &len));
  CHECK(from.sin_port == a.sin_port);
  CHECK(recvfrom(fdb, buf, sizeof(buf), 0, (struct sockaddr*)&from, &len) == 5);
  CHECK(!memcmp(buf, "hello", 5));

  // nothing more comes
  CHECK(!setsockopt(fdb, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)));
  start = now_ms();
  CHECK(recv(fdb, buf, sizeof(buf), 0) == -1);
  CHECK(errno == EAGAIN);
  CHECK(now_ms() - start >= 150);
  CHECK(!close(fda));
  CHECK(!close(fdb));

  return 0;
}


static int
test_socketpair(void) {
  union {
    struct cmsghdr hdr;
    char buf[CMSG_SPACE(sizeof(int))];
  } control;
  char c = 'x';
  struct iovec iov = {.iov_base = &c, .iov_len = 1};
  struct msghdr msg = {.msg_iov = &iov, .msg_iovlen = 1,
                       .msg_control = control.buf,
                       .msg_controllen = sizeof(control.buf)};
  struct cmsghdr *cmsg;
  int pipefd[2];
  int sv[2];
  int fd;

  CHECK(!socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, sv));
  CHECK(fcntl(sv[0], F_GETFD) & FD_CLOEXEC);
  CHECK(!pipe2(pipefd, O_CLOEXEC));

  // send the end of the pipe that is for writing
  memset(&control, 0, sizeof(control));
  cmsg = CMSG_FIRSTHDR(&msg);
  cmsg->cmsg_level = SOL_SOCKET;
  cmsg->cmsg_type = SCM_RIGHTS;
  cmsg->cmsg_len = CMSG_LEN(sizeof(int));
  memcpy(CMSG_DATA(cmsg), &pipefd[1], sizeof(int));
  CHECK(sendmsg(sv[0], &msg, 0) == 1);

  memset(&control, 0, sizeof(control));
  msg.msg_controllen = sizeof(control.buf);
  CHECK(recvmsg(sv[1], &msg, 0) == 1);
  CHECK((cmsg=CMSG_FIRSTHDR(&msg)));
  CHECK(cmsg->cmsg_type == SCM_RIGHTS);
  memcpy(&fd, CMSG_DATA(cmsg), sizeof(int));
  CHECK(fd != pipefd[1]);
  CHECK(write(fd, "y", 1) == 1);
  CHECK(read(pipefd[0], &c, 1) == 1 && c == 'y');

  close(fd);
  close(pipefd[0]);
  close(pipefd[1]);
  close(sv[0]);
  close(sv[1]);

  return 0;
}


static int
test_unix_socket(void) {
  struct sockaddr_un sun = {.sun_family = AF_UNIX};
  int server;
  int fd, fd2;
  char c;

  CHECK(snprintf(sun.sun_path, sizeof(sun.sun_path), "%s/s", dir) <
        sizeof(sun.sun_path));
  sun.sun_len = SUN_LEN(&sun);
  CHECK((server=socket(AF_UNIX, SOCK_STREAM, 0)) >= 0);
  if(bind(server, (struct sockaddr*)&sun, sizeof(sun))) {
    // the file system of /user on the PS5 does not have these
    CHECK(errno == EOPNOTSUPP);
    print("not in /user, ");
    snprintf(sun.sun_path, sizeof(sun.sun_path), "/system_tmp/libc_sys_test_%d",
             (int)getpid());
    sun.sun_len = SUN_LEN(&sun);
    CHECK(!bind(server, (struct sockaddr*)&sun, sizeof(sun)));
  }
  CHECK(!listen(server, 1));
  CHECK((fd=socket(AF_UNIX, SOCK_STREAM, 0)) >= 0);
  CHECK(!connect(fd, (struct sockaddr*)&sun, sizeof(sun)));
  CHECK((fd2=accept(server, 0, 0)) >= 0);
  CHECK(write(fd, "z", 1) == 1);
  CHECK(read(fd2, &c, 1) == 1 && c == 'z');
  close(fd2);
  close(fd);
  close(server);
  CHECK(!unlink(sun.sun_path));

  return 0;
}


static int
test_kqueue(void) {
  struct timespec ts = {.tv_sec = TIMEOUT_MS / 1000};
  struct kevent ev[2];
  int pipefd[2];
  int kq;

  CHECK((kq=kqueue()) >= 0);
  CHECK(!pipe(pipefd));
  EV_SET(&ev[0], pipefd[0], EVFILT_READ, EV_ADD, 0, 0, &ts);
  CHECK(!kevent(kq, ev, 1, 0, 0, 0));
  CHECK(write(pipefd[1], "abc", 3) == 3);
  memset(ev, 0, sizeof(ev));
  CHECK(kevent(kq, 0, 0, ev, 2, &ts) == 1);
  CHECK(ev[0].ident == pipefd[0] && ev[0].filter == EVFILT_READ);
  CHECK(ev[0].data == 3 && ev[0].udata == &ts);
  EV_SET(&ev[0], pipefd[0], EVFILT_READ, EV_DELETE, 0, 0, 0);
  EV_SET(&ev[1], 7, EVFILT_TIMER, EV_ADD | EV_ONESHOT, 0, 100, 0);
  CHECK(!kevent(kq, ev, 2, 0, 0, 0));
  CHECK(kevent(kq, 0, 0, ev, 2, &ts) == 1);
  CHECK(ev[0].ident == 7 && ev[0].filter == EVFILT_TIMER);
  close(pipefd[0]);
  close(pipefd[1]);
  close(kq);

  return 0;
}


static int
test_ppoll(void) {
  struct timespec ts = {.tv_nsec = 100000000};
  struct pollfd pfd = {.events = POLLIN};
  int pipefd[2];
  long start;

  CHECK(!pipe(pipefd));
  pfd.fd = pipefd[0];
  start = now_ms();
  CHECK(!ppoll(&pfd, 1, &ts, 0));
  CHECK(now_ms() - start >= 90);
  CHECK(!close(pipefd[1]));
  CHECK(ppoll(&pfd, 1, &ts, 0) == 1);
  CHECK(pfd.revents & POLLHUP);
  CHECK(!close(pipefd[0]));

  return 0;
}


static int
test_getaddrinfo(void) {
  struct addrinfo hints = {.ai_family = AF_INET, .ai_socktype = SOCK_STREAM};
  struct sockaddr_in *sin;
  struct addrinfo *res;
  struct hostent *he;

  CHECK(!getaddrinfo("localhost", "http", &hints, &res));
  sin = (struct sockaddr_in*)res->ai_addr;
  CHECK(sin->sin_addr.s_addr == htonl(INADDR_LOOPBACK));
  CHECK(sin->sin_port == htons(80));
  freeaddrinfo(res);

  CHECK(!getaddrinfo("10.1.2.3", "8080", &hints, &res));
  sin = (struct sockaddr_in*)res->ai_addr;
  CHECK(sin->sin_addr.s_addr == inet_addr("10.1.2.3"));
  CHECK(sin->sin_port == htons(8080));
  freeaddrinfo(res);

  CHECK((he=gethostbyname("127.0.0.1")));
  CHECK(*(in_addr_t*)he->h_addr_list[0] == htonl(INADDR_LOOPBACK));

  return 0;
}


static int
test_ipv6_names(void) {
  struct addrinfo hints = {.ai_family = AF_INET6, .ai_socktype = SOCK_STREAM};
  struct addrinfo *res;
  struct sockaddr_in6 *sin6;
  struct hostent *he;
  char addr[64];
  char port[32];

  CHECK(!getaddrinfo("localhost", "http", &hints, &res));
  sin6 = (struct sockaddr_in6*)res->ai_addr;
  CHECK(IN6_IS_ADDR_LOOPBACK(&sin6->sin6_addr));
  CHECK(sin6->sin6_port == htons(80));
  freeaddrinfo(res);

  CHECK(!getaddrinfo("2001:db8::1", "8080", &hints, &res));
  CHECK(!getnameinfo(res->ai_addr, res->ai_addrlen, addr, sizeof(addr), port,
                     sizeof(port), NI_NUMERICHOST | NI_NUMERICSERV));
  CHECK(!strcmp(addr, "2001:db8::1"));
  CHECK(!strcmp(port, "8080"));
  freeaddrinfo(res);

  // both kinds of address
  hints.ai_family = AF_UNSPEC;
  CHECK(!getaddrinfo("localhost", 0, &hints, &res));
  CHECK(res->ai_next);
  CHECK(res->ai_family != res->ai_next->ai_family);
  freeaddrinfo(res);

  CHECK((he=gethostbyname2("localhost", AF_INET6)));
  CHECK(he->h_addrtype == AF_INET6);
  CHECK(IN6_IS_ADDR_LOOPBACK((struct in6_addr*)he->h_addr_list[0]));

  return 0;
}


// The first address has to be one that can be reached, also if the host has an
// IPv6 address and the network does not support that.
static int
test_dns_order(void) {
  struct addrinfo hints = {.ai_socktype = SOCK_DGRAM};
  struct addrinfo *res;
  int count = 0;
  int ipv6 = 0;
  int err;
  int fd;

  CHECK(!getaddrinfo(dns_host, "http", &hints, &res));
  for(struct addrinfo *ai=res; ai; ai=ai->ai_next) {
    count++;
    ipv6 += ai->ai_family == AF_INET6;
  }
  print("%d addresses, %d are IPv6, ", count, ipv6);
  CHECK((fd=socket(res->ai_family, res->ai_socktype, res->ai_protocol)) >= 0);
  err = connect(fd, res->ai_addr, res->ai_addrlen);
  close(fd);
  freeaddrinfo(res);
  CHECK(!err);

  return 0;
}


static void*
lookup_thread(void *arg) {
  struct addrinfo hints = {.ai_family = AF_INET, .ai_socktype = SOCK_STREAM};
  struct addrinfo *res;

  for(int i=0; i<5; i++) {
    if(getaddrinfo(i % 2 ? "localhost" : dns_host, "http", &hints, &res)) {
      return arg;
    }
    freeaddrinfo(res);
  }

  return 0;
}


static int
test_dns_threads(void) {
  pthread_t threads[4];
  int errors = 0;
  void *ret;

  for(int i=0; i<4; i++) {
    CHECK(!pthread_create(&threads[i], 0, lookup_thread, &threads[i]));
  }
  for(int i=0; i<4; i++) {
    CHECK(!pthread_join(threads[i], &ret));
    errors += ret != 0;
  }
  CHECK(!errors);

  return 0;
}


static int
test_services(void) {
  struct protoent *pe;
  struct servent *se;
  int count = 0;

  CHECK((se=getservbyname("https", "tcp")));
  CHECK(se->s_port == htons(443));
  CHECK((se=getservbyport(htons(53), "udp")));
  CHECK(!strcmp(se->s_name, "domain"));
  CHECK(!strcmp(se->s_proto, "udp"));
  CHECK((se=getservbyname("http", 0)));
  CHECK(!strcmp(se->s_proto, "tcp"));
  CHECK(!getservbyname("does-not-exist", 0));
  setservent(0);
  while((se=getservent())) {
    count++;
  }
  endservent();
  print("%d services, ", count);
  CHECK(count);

  CHECK((pe=getprotobyname("udp")));
  CHECK(pe->p_proto == IPPROTO_UDP);
  CHECK((pe=getprotobyname("TCP")));
  CHECK(pe->p_proto == IPPROTO_TCP);
  CHECK((pe=getprotobynumber(IPPROTO_ICMP)));
  CHECK(!strcmp(pe->p_name, "icmp"));
  CHECK(!getprotobyname("does-not-exist"));
  count = 0;
  setprotoent(0);
  while((pe=getprotoent())) {
    count++;
  }
  endprotoent();
  print("%d protocols, ", count);
  CHECK(count);

  return 0;
}


static int
test_res_query(void) {
  unsigned char answer[4096];
  unsigned char query[512];
  ns_msg msg;
  ns_rr rr;
  int len;

  CHECK(!res_init());
  CHECK((len=res_query(dns_host, ns_c_in, ns_t_a, answer,
                       sizeof(answer))) > 0);
  CHECK(!ns_initparse(answer, len, &msg));
  CHECK(ns_msg_count(msg, ns_s_an) > 0);
  CHECK(!ns_parserr(&msg, ns_s_an, 0, &rr));
  CHECK(res_search(dns_host, ns_c_in, ns_t_ns, answer, sizeof(answer)) > 0);

  CHECK((len=res_mkquery(ns_o_query, dns_host, ns_c_in, ns_t_a, 0, 0, 0, query,
                         sizeof(query))) > 0);
  CHECK(res_send(query, len, answer, sizeof(answer)) > 0);
  CHECK(res_query("does-not-exist.invalid", ns_c_in, ns_t_a, answer,
                  sizeof(answer)) == -1);
  CHECK(h_errno == HOST_NOT_FOUND);

  return 0;
}


// Needs a connection to the internet.
static int
test_dns(void) {
  struct addrinfo hints = {.ai_family = AF_INET, .ai_socktype = SOCK_STREAM};
  struct addrinfo *res;
  char addr[64];
  char host[NI_MAXHOST];
  int err;

  if((err=getaddrinfo(dns_host, "http", &hints, &res))) {
    print("%s: %s, ", dns_host, gai_strerror(err));
    return __LINE__;
  }
  CHECK(!getnameinfo(res->ai_addr, res->ai_addrlen, addr, sizeof(addr), 0, 0,
                     NI_NUMERICHOST));
  print("%s is %s, ", dns_host, addr);
  freeaddrinfo(res);

  // without hints, this first looks for a network interface
  CHECK(!getaddrinfo(dns_host, "http", 0, &res));
  freeaddrinfo(res);

  // the other way around, not all addresses have a name
  hints.ai_flags = AI_NUMERICHOST;
  CHECK(!getaddrinfo("8.8.8.8", 0, &hints, &res));
  err = getnameinfo(res->ai_addr, res->ai_addrlen, host, sizeof(host), 0, 0,
                    NI_NAMEREQD);
  print("8.8.8.8 is %s, ", err ? gai_strerror(err) : host);
  freeaddrinfo(res);

  // a name that does not exist
  hints.ai_flags = 0;
  err = getaddrinfo("does-not-exist.invalid", 0, &hints, &res);
  print("a bad name gives \"%s\", ", err ? gai_strerror(err) : "an address");
  CHECK(err == EAI_NONAME);

  return 0;
}


// Needs a connection to the internet.
static int
test_http(void) {
  struct addrinfo hints = {.ai_family = AF_INET, .ai_socktype = SOCK_STREAM};
  struct timeval tv = {.tv_sec = 10};
  struct addrinfo *res;
  char line[200];
  FILE *f;
  int fd;

  CHECK(!getaddrinfo(dns_host, "http", &hints, &res));
  CHECK((fd=socket(res->ai_family, res->ai_socktype, res->ai_protocol)) >= 0);
  CHECK(!setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv)));
  CHECK(!setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)));
  CHECK(!connect(fd, res->ai_addr, res->ai_addrlen));
  freeaddrinfo(res);

  CHECK((f=fdopen(fd, "r+")));
  CHECK(fprintf(f, "HEAD / HTTP/1.0\r\nHost: %s\r\n\r\n", dns_host) > 0);
  CHECK(!fflush(f));
  CHECK(!fseek(f, 0, SEEK_CUR) || errno == ESPIPE);
  CHECK(fgets(line, sizeof(line), f));
  line[strcspn(line, "\r\n")] = 0;
  print("%s, ", line);
  CHECK(!strncmp(line, "HTTP/", 5));
  CHECK(!fclose(f));

  return 0;
}


static int nb_visited;


static int
visit(const char *path, const struct stat *st, int type, struct FTW *ftw) {
  nb_visited++;
  return 0;
}


static int
remove_entry(const char *path, const struct stat *st, int type,
             struct FTW *ftw) {
  return remove(path);
}


// More files than what fits in the buffer of opendir().
static int
test_many_files(void) {
  struct dirent **list;
  struct dirent *e;
  char path[1024];
  char name[256];
  glob_t g;
  int count = 0;
  long pos = -1;
  DIR *d;
  int fd;

  snprintf(path, sizeof(path), "%s/many", dir);
  CHECK(!mkdir(path, 0700));
  for(int i=0; i<NB_FILES; i++) {
    snprintf(path, sizeof(path), "%s/many/a_file_with_a_rather_long_name_%04d",
             dir, i);
    CHECK((fd=open(path, O_CREAT | O_EXCL | O_WRONLY, 0600)) >= 0);
    CHECK(!close(fd));
  }

  snprintf(path, sizeof(path), "%s/many", dir);
  CHECK((d=opendir(path)));
  errno = 0;
  while((e=readdir(d))) {
    if(count++ == 2500) {
      strlcpy(name, e->d_name, sizeof(name));
      pos = telldir(d);
      CHECK((e=readdir(d)));
      strlcpy(name, e->d_name, sizeof(name));
      count++;
    }
  }
  CHECK(!errno);
  CHECK(count == NB_FILES + 2);
  CHECK(pos != -1);
  seekdir(d, pos);
  CHECK((e=readdir(d)));
  CHECK(!strcmp(e->d_name, name));
  CHECK(!closedir(d));

  CHECK((count=scandir(path, &list, 0, alphasort)) == NB_FILES + 2);
  CHECK(!strcmp(list[count - 1]->d_name,
                "a_file_with_a_rather_long_name_2999"));
  for(int i=0; i<count; i++) {
    free(list[i]);
  }
  free(list);

  snprintf(path, sizeof(path), "%s/many/*_12??", dir);
  CHECK(!glob(path, 0, 0, &g));
  CHECK(g.gl_pathc == 100);
  globfree(&g);

  snprintf(path, sizeof(path), "%s/many", dir);
  CHECK(!nftw(path, visit, 10, FTW_PHYS));
  CHECK(nb_visited == NB_FILES + 1);
  CHECK(!nftw(path, remove_entry, 10, FTW_PHYS | FTW_DEPTH));
  CHECK(access(path, F_OK) == -1 && errno == ENOENT);

  return 0;
}


static int
test_file_calls(void) {
  struct timespec times[2] = {{.tv_sec = 1000000000}, {.tv_sec = 1100000000}};
  struct iovec iov[2] = {{.iov_base = "hello ", .iov_len = 6},
                         {.iov_base = "world", .iov_len = 5}};
  struct statvfs vfs;
  struct stat st;
  char path[1024];
  char path2[1024];
  char buf[1024];
  char cwd[1024];
  int fd, fd2;

  snprintf(path, sizeof(path), "%s/file", dir);
  snprintf(path2, sizeof(path2), "%s/renamed", dir);
  CHECK((fd=open(path, O_CREAT | O_EXCL | O_RDWR | O_CLOEXEC, 0640)) >= 0);
  CHECK(writev(fd, iov, 2) == 11);
  CHECK(pwrite(fd, "W", 1, 6) == 1);
  CHECK(pread(fd, buf, 5, 6) == 5 && !memcmp(buf, "World", 5));
  CHECK(!ftruncate(fd, 100000));
  CHECK(!fsync(fd));
  CHECK(!fstat(fd, &st));
  CHECK(st.st_size == 100000 && S_ISREG(st.st_mode));
  CHECK(!futimens(fd, times));
  CHECK(!stat(path, &st));
  CHECK(st.st_mtim.tv_sec == 1100000000);

  // a lock on another open of the same file
  CHECK((fd2=open(path, O_RDWR)) >= 0);
  CHECK(!flock(fd, LOCK_EX));
  CHECK(flock(fd2, LOCK_EX | LOCK_NB) == -1 && errno == EWOULDBLOCK);
  CHECK(!flock(fd, LOCK_UN));
  CHECK(!flock(fd2, LOCK_EX | LOCK_NB));
  CHECK(!close(fd2));
  CHECK(!lockf(fd, F_LOCK, 0));
  CHECK(!lockf(fd, F_ULOCK, 0));
  CHECK(!close(fd));

  CHECK(!rename(path, path2));
  CHECK(access(path, F_OK) == -1 && errno == ENOENT);
  CHECK(!faccessat(AT_FDCWD, path2, R_OK, 0));
  CHECK(!statvfs(path2, &vfs));
  print("%lu MiB free, ", (unsigned long)vfs.f_bavail * vfs.f_frsize >> 20);

  // the folder can be behind a link
  CHECK(getcwd(cwd, sizeof(cwd)));
  CHECK(!chdir(dir));
  CHECK(realpath("renamed", buf));
  CHECK(strrchr(buf, '/') && !strcmp(strrchr(buf, '/'), "/renamed"));
  CHECK(!chdir(cwd));
  CHECK(!unlink(path2));

  return 0;
}


// Not all file systems of the consoles have these.
static int
test_links(void) {
  char path[1024];
  char path2[1024];
  char buf[1024];
  ssize_t n;
  int fd;

  snprintf(path, sizeof(path), "%s/target", dir);
  snprintf(path2, sizeof(path2), "%s/link", dir);
  CHECK((fd=open(path, O_CREAT | O_EXCL | O_RDWR, 0600)) >= 0);
  CHECK(!close(fd));
  if(symlink("target", path2)) {
    print("no symbolic links here (errno %d), ", errno);
  } else {
    CHECK((n=readlink(path2, buf, sizeof(buf))) == 6);
    CHECK(!memcmp(buf, "target", 6));
    CHECK(realpath(path2, buf));
    CHECK(!strcmp(strrchr(buf, '/'), "/target"));
    CHECK(!unlink(path2));
  }
  if(link(path, path2)) {
    print("no hard links here (errno %d), ", errno);
  } else {
    CHECK(!unlink(path2));
  }
  CHECK(!unlink(path));

  return 0;
}


static int
test_temporary_files(void) {
  char name[L_tmpnam];
  char *ptr;
  FILE *f;

  CHECK(tmpnam(name));
  CHECK(access(name, F_OK) == -1 && errno == ENOENT);
  CHECK((ptr=tempnam(dir, "abc")));
  CHECK(!strncmp(ptr, dir, strlen(dir)));
  CHECK(!strncmp(ptr + strlen(dir), "/abc", 4));
  free(ptr);
  CHECK((ptr=tempnam(0, 0)));
  free(ptr);

  // $TMPDIR is used if it is set
  CHECK(!setenv("TMPDIR", dir, 1));
  CHECK((ptr=tempnam(0, "abc")));
  CHECK(!strncmp(ptr, dir, strlen(dir)));
  free(ptr);
  CHECK((f=tmpfile()));
  CHECK(!fclose(f));
  CHECK(!setenv("TMPDIR", "/does-not-exist", 1));
  CHECK(!tmpfile());
  CHECK(!unsetenv("TMPDIR"));
  CHECK((f=tmpfile()));
  CHECK(fputs("hello", f) >= 0);
  rewind(f);
  CHECK(fgetc(f) == 'h');
  CHECK(!fclose(f));

  return 0;
}


static int
test_file_times(void) {
  struct timespec times[2] = {{.tv_sec = 1000000}, {.tv_sec = 2000000}};
  struct stat st;
  char path[600];
  int fd;

  snprintf(path, sizeof(path), "%s/times", dir);
  CHECK((fd=open(path, O_CREAT | O_RDWR, 0600)) >= 0);
  CHECK(!utimensat(AT_FDCWD, path, times, 0));
  CHECK(!stat(path, &st));
  CHECK(st.st_mtime == 2000000);

  // leave one, and set the other to the current time
  times[0].tv_nsec = UTIME_NOW;
  times[1].tv_nsec = UTIME_OMIT;
  CHECK(!futimens(fd, times));
  CHECK(!fstat(fd, &st));
  CHECK(st.st_mtime == 2000000);
  times[0].tv_nsec = UTIME_OMIT;
  times[1].tv_nsec = UTIME_NOW;
  CHECK(!utimensat(AT_FDCWD, path, times, 0));
  CHECK(!stat(path, &st));
  CHECK(st.st_mtime > 2000000);

  times[0].tv_nsec = 1000000000;
  CHECK(utimensat(AT_FDCWD, path, times, 0) == -1 && errno == EINVAL);
  CHECK(!close(fd));
  CHECK(!unlink(path));

  return 0;
}


static int
test_syslog(void) {
  char buf[256] = "";
  int fds[2];
  int fd;

  CHECK(!pipe(fds));
  CHECK((fd=dup(STDERR_FILENO)) >= 0);
  CHECK(dup2(fds[1], STDERR_FILENO) >= 0);
  openlog("libc_sys_test", LOG_PERROR, LOG_USER);
  setlogmask(LOG_UPTO(LOG_WARNING));
  syslog(LOG_INFO, "not logged");
  errno = ENOENT;
  syslog(LOG_ERR, "number %d, %m", 42);
  closelog();
  CHECK(setlogmask(0xff) == LOG_UPTO(LOG_WARNING));
  CHECK(dup2(fd, STDERR_FILENO) >= 0);
  CHECK(!close(fd));
  CHECK(!close(fds[1]));
  CHECK(read(fds[0], buf, sizeof(buf) - 1) > 0);
  CHECK(!close(fds[0]));
  CHECK(!strcmp(buf, "libc_sys_test: number 42, No such file or directory\n"));

  return 0;
}


static int
test_sysv_semaphore(void) {
  union semun arg = {.val = 7};
  int id;
  int val;

  if((id=semget(IPC_PRIVATE, 1, IPC_CREAT | 0600)) < 0) {
    print("not available (errno %d), ", errno);
    return 0;
  }
  val = semctl(id, 0, SETVAL, arg) ? -1 : semctl(id, 0, GETVAL);
  CHECK(!semctl(id, 0, IPC_RMID));
  CHECK(val == 7);

  return 0;
}


static int
test_mmap(void) {
  size_t size = 1 << 20;
  char path[1024];
  char *p, *q;
  char c;
  int fd;

  CHECK((p=mmap(0, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1,
                0)) != MAP_FAILED);
  CHECK(!p[0] && !p[size - 1]);
  memset(p, 1, size);
  CHECK(!mprotect(p, size, PROT_READ));
  CHECK(p[size - 1] == 1);
  CHECK(!munmap(p, size));

  snprintf(path, sizeof(path), "%s/map", dir);
  CHECK((fd=open(path, O_CREAT | O_EXCL | O_RDWR, 0600)) >= 0);
  CHECK(!ftruncate(fd, size));
  CHECK(pwrite(fd, "x", 1, 70000) == 1);
  CHECK((p=mmap(0, size, PROT_READ, MAP_PRIVATE, fd, 0)) != MAP_FAILED);
  CHECK(p[70000] == 'x' && !p[70001]);
  CHECK(!munmap(p, size));

  // writing to a file this way is not something all file systems have
  q = mmap(0, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if(q == MAP_FAILED) {
    print("no shared mapping of files (errno %d), ", errno);
  } else {
    q[5] = 'y';
    CHECK(!msync(q, size, MS_SYNC));
    CHECK(pread(fd, &c, 1, 5) == 1 && c == 'y');
    CHECK(!munmap(q, size));
  }
  CHECK(!close(fd));
  CHECK(!unlink(path));

  return 0;
}


static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
static sem_t sem;
static int turn;


static void*
cond_thread(void *arg) {
  for(int i=0; i<1000; i++) {
    pthread_mutex_lock(&mutex);
    while(turn != 1) {
      pthread_cond_wait(&cond, &mutex);
    }
    turn = 0;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
  }
  sem_post(&sem);

  return 0;
}


static void*
sleeping_thread(void *arg) {
  sleep(100);

  return 0;
}


static int
c11_thread(void *arg) {
  return 42;
}


static void
on_sleep_signal(int sig) {
}


static int
test_clock_nanosleep(void) {
  struct itimerval timer = {.it_value = {.tv_usec = 50000}};
  struct sigaction sa = {.sa_handler = on_sleep_signal};
  struct sigaction old;
  struct timespec left = {0};
  struct timespec ts = {.tv_nsec = 100000000};
  long start = now_ms();
  int err;

  CHECK(!clock_nanosleep(CLOCK_MONOTONIC, 0, &ts, 0));
  CHECK(now_ms() - start >= 100);

  // until a given time, which can also be in the past
  start = now_ms();
  CHECK(!clock_gettime(CLOCK_REALTIME, &ts));
  CHECK(!clock_nanosleep(CLOCK_REALTIME, TIMER_ABSTIME, &ts, 0));
  CHECK(now_ms() - start < 50);
  ts.tv_nsec += 100000000;
  if(ts.tv_nsec >= 1000000000) {
    ts.tv_sec++;
    ts.tv_nsec -= 1000000000;
  }
  CHECK(!clock_nanosleep(CLOCK_REALTIME, TIMER_ABSTIME, &ts, 0));
  CHECK(now_ms() - start >= 90);

  ts.tv_nsec = -1;
  CHECK(clock_nanosleep(CLOCK_REALTIME, 0, &ts, 0) == EINVAL);
  ts.tv_nsec = 0;
  CHECK(clock_nanosleep(1000, 0, &ts, 0) == EINVAL);

  // a signal ends the sleep
  ts.tv_sec = 2;
  CHECK(!sigaction(SIGALRM, &sa, &old));
  CHECK(!setitimer(ITIMER_REAL, &timer, 0));
  err = clock_nanosleep(CLOCK_MONOTONIC, 0, &ts, &left);
  CHECK(!sigaction(SIGALRM, &old, 0));
  CHECK(err == EINTR);
  CHECK(left.tv_sec == 1);

  return 0;
}


static int
test_fcntl(void) {
  struct flock lock = {.l_type=F_WRLCK, .l_whence=SEEK_SET};
  char path[L_tmpnam];
  int copy;
  int fd;

  CHECK(tmpnam(path));
  CHECK((fd=open(path, O_CREAT | O_EXCL | O_RDWR, 0600)) >= 0);
  CHECK(!fcntl(fd, F_GETFD));

  CHECK((copy=fcntl(fd, F_DUPFD, 40)) >= 40);
  CHECK(!fcntl(copy, F_GETFD));
  CHECK(fcntl(fd, F_DUP2FD_CLOEXEC, copy) == copy);
  CHECK(fcntl(copy, F_GETFD) == FD_CLOEXEC);
  CHECK(write(copy, "x", 1) == 1);
  CHECK(!close(copy));

  CHECK((copy=fcntl(fd, F_DUPFD_CLOEXEC, 40)) >= 40);
  CHECK(fcntl(copy, F_GETFD) == FD_CLOEXEC);
  CHECK(write(copy, "x", 1) == 1);
  CHECK(!close(copy));
  CHECK(fcntl(copy, F_DUPFD_CLOEXEC, 0) == -1 && errno == EBADF);
  CHECK(lseek(fd, 0, SEEK_END) == 2);

  CHECK(!fcntl(fd, F_SETFL, O_NONBLOCK));
  CHECK(fcntl(fd, F_GETFL) & O_NONBLOCK);
  CHECK(!fcntl(fd, F_SETLKW, &lock));
  lock.l_type = F_UNLCK;
  CHECK(!fcntl(fd, F_SETLKW, &lock));

  CHECK(!close(fd));
  CHECK(!unlink(path));

  return 0;
}


static int
test_dup3(void) {
  int fds[2];
  int fd;

  CHECK(!pipe(fds));
  CHECK((fd=dup(fds[1])) >= 0);
  CHECK(dup3(fds[1], fd, O_CLOEXEC) == fd);
  CHECK(fcntl(fd, F_GETFD) == FD_CLOEXEC);
  CHECK(dup3(fds[1], fd, 0) == fd);
  CHECK(!fcntl(fd, F_GETFD));
  CHECK(write(fd, "x", 1) == 1);
  CHECK(dup3(fd, fd, 0) == -1 && errno == EINVAL);
  CHECK(dup3(fds[1], fd, O_APPEND) == -1 && errno == EINVAL);
  CHECK(!close(fd));
  CHECK(!close(fds[0]));
  CHECK(!close(fds[1]));

  return 0;
}


static int
test_threads(void) {
  struct timespec ts;
  pthread_t thread;
  cpuset_t cpus;
  void *ret;
  thrd_t thrd;
  int res;

  CHECK(!sem_init(&sem, 0, 0));
  CHECK(!pthread_create(&thread, 0, cond_thread, 0));
  for(int i=0; i<1000; i++) {
    pthread_mutex_lock(&mutex);
    while(turn != 0) {
      pthread_cond_wait(&cond, &mutex);
    }
    turn = 1;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
  }
  CHECK(!sem_wait(&sem));
  CHECK(!pthread_join(thread, 0));
  CHECK(sem_trywait(&sem) == -1 && errno == EAGAIN);
  CHECK(!sem_destroy(&sem));

  // nobody signals this
  CHECK(!clock_gettime(CLOCK_REALTIME, &ts));
  ts.tv_sec++;
  CHECK(!pthread_mutex_lock(&mutex));
  CHECK(pthread_cond_timedwait(&cond, &mutex, &ts) == ETIMEDOUT);
  CHECK(!pthread_mutex_unlock(&mutex));

  CHECK(!pthread_create(&thread, 0, sleeping_thread, 0));
  CHECK(!pthread_cancel(thread));
  CHECK(!pthread_join(thread, &ret));
  CHECK(ret == PTHREAD_CANCELED);

  CHECK(thrd_create(&thrd, c11_thread, 0) == thrd_success);
  CHECK(thrd_join(thrd, &res) == thrd_success);
  CHECK(res == 42);

  CHECK(!sched_getaffinity(0, sizeof(cpus), &cpus));
  print("may use %d CPUs, ", (int)CPU_COUNT(&cpus));

  return 0;
}


static void*
receiving_thread(void *arg) {
  int *fds = arg;
  char c;

  // the second element tells which function to use
  if(fds[1]) {
    recvfrom(fds[0], &c, 1, 0, 0, 0);
  } else {
    recv(fds[0], &c, 1, 0);
  }

  return 0;
}


// A thread that waits for data can be canceled.
static int
test_cancel_receive(void) {
  pthread_t thread;
  void *ret;
  int sv[2];

  for(int i=0; i<2; i++) {
    CHECK(!socketpair(AF_UNIX, SOCK_STREAM, 0, sv));
    int arg[2] = {sv[0], i};

    CHECK(!pthread_create(&thread, 0, receiving_thread, arg));
    usleep(100000);
    CHECK(!pthread_cancel(thread));
    usleep(100000);
    CHECK(write(sv[1], "x", 1) == 1); // ends a thread that is still there
    CHECK(!pthread_join(thread, &ret));
    CHECK(ret == PTHREAD_CANCELED);
    CHECK(!close(sv[0]));
    CHECK(!close(sv[1]));
  }

  return 0;
}


static int
test_thread_names(void) {
  char old[64];
  char name[64];
  pthread_t thread;

  // of this thread
  pthread_get_name_np(pthread_self(), old, sizeof(old));
  pthread_set_name_np(pthread_self(), "main thread");
  pthread_get_name_np(pthread_self(), name, sizeof(name));
  CHECK(!strcmp(name, "main thread"));

  // a small buffer gets the start of the name, and nothing is written after it
  memset(name, 'x', sizeof(name));
  pthread_get_name_np(pthread_self(), name, 5);
  CHECK(!strcmp(name, "main"));
  CHECK(name[5] == 'x');

  // a name has at most 31 characters, a longer one is rejected
  pthread_set_name_np(pthread_self(), "1234567890123456789012345678901");
  pthread_get_name_np(pthread_self(), name, sizeof(name));
  CHECK(!strcmp(name, "1234567890123456789012345678901"));
  pthread_set_name_np(pthread_self(), "12345678901234567890123456789012");
  pthread_get_name_np(pthread_self(), name, sizeof(name));
  CHECK(!strcmp(name, "1234567890123456789012345678901"));
  pthread_set_name_np(pthread_self(), old);

  // of another thread
  CHECK(!pthread_create(&thread, 0, sleeping_thread, 0));
  pthread_set_name_np(thread, "sleeper");
  pthread_get_name_np(thread, name, sizeof(name));
  CHECK(!pthread_cancel(thread));
  CHECK(!pthread_join(thread, 0));
  CHECK(!strcmp(name, "sleeper"));

  return 0;
}


static int
test_system_info(void) {
  struct utsname uts;
  struct rusage ru;
  char host[256];
  long n;

  CHECK(!uname(&uts));
  print("%s %s %s, ", uts.sysname, uts.release, uts.machine);
  CHECK(!gethostname(host, sizeof(host)));
  CHECK((n=sysconf(_SC_NPROCESSORS_ONLN)) > 0);
  print("%ld CPUs, ", n);
  CHECK(sysconf(_SC_PAGESIZE) == getpagesize());
  CHECK(!getrusage(RUSAGE_SELF, &ru));
  CHECK(ru.ru_maxrss > 0);

  return 0;
}


static int
test_sleep(void) {
  struct timespec ts = {.tv_nsec = 200000000};
  long start = now_ms();
  long ms;

  CHECK(!nanosleep(&ts, 0));
  CHECK(!usleep(100000));
  ms = now_ms() - start;
  print("300 ms took %ld ms, ", ms);
  CHECK(ms >= 290 && ms < 1000);

  return 0;
}


static int __attribute__((noinline))
test_backtrace(void) {
  void *frames[20];
  char expected[64];
  char buf[64] = "";
  char **symbols;
  int fds[2];
  size_t n;

  CHECK((n=backtrace(frames, 20)) > 0);
  CHECK((symbols=backtrace_symbols(frames, n)));
  print("%d frames, %s, ", (int)n, symbols[0]);
  free(symbols);

  // the first address is in this function
  CHECK(frames[0] > (void*)test_backtrace);
  CHECK((char*)frames[0] < (char*)test_backtrace + 1000);

  CHECK((symbols=backtrace_symbols_fmt(frames, n, "address %a")));
  snprintf(expected, sizeof(expected), "address %p", frames[n - 1]);
  CHECK(!strcmp(symbols[n - 1], expected));
  free(symbols);

  CHECK(!pipe(fds));
  CHECK(!backtrace_symbols_fd_fmt(frames, 1, fds[1], "%a"));
  CHECK(!close(fds[1]));
  CHECK(read(fds[0], buf, sizeof(buf) - 1) > 0);
  CHECK(!close(fds[0]));
  snprintf(expected, sizeof(expected), "%p\n", frames[0]);
  CHECK(!strcmp(buf, expected));

  return 0;
}


static int
test_processes(void) {
  int pipefd[2];
  int status;
  char c;
  pid_t pid;

  CHECK(!pipe(pipefd));
  CHECK((pid=fork()) >= 0);
  if(!pid) {
    close(pipefd[0]);
    write(pipefd[1], "c", 1);
    _exit(7);
  }
  CHECK(!close(pipefd[1]));
  CHECK(read(pipefd[0], &c, 1) == 1 && c == 'c');
  CHECK(!read(pipefd[0], &c, 1));
  CHECK(!close(pipefd[0]));
  CHECK(waitpid(pid, &status, 0) == pid);
  CHECK(WIFEXITED(status) && WEXITSTATUS(status) == 7);
  CHECK(waitpid(pid, &status, 0) == -1 && errno == ECHILD);

  CHECK((pid=fork()) >= 0);
  if(!pid) {
    sleep(100);
    _exit(0);
  }
  CHECK(!waitpid(pid, &status, WNOHANG));
  CHECK(!kill(pid, SIGKILL));
  CHECK(waitpid(pid, &status, 0) == pid);
  CHECK(WIFSIGNALED(status) && WTERMSIG(status) == SIGKILL);

  // ignored, since signal handlers do not work in every child on the PS5
  CHECK((pid=fork()) >= 0);
  if(!pid) {
    signal(SIGUSR1, SIG_IGN);
    _exit(raise(SIGUSR1) ? 1 : 0);
  }
  CHECK(waitpid(pid, &status, 0) == pid);
  CHECK(WIFEXITED(status) && !WEXITSTATUS(status));

  return 0;
}


// The PS4 crashes here if the child gets the mapped file
static int
test_fork_mmap(void) {
  size_t size = 1 << 20;
  char path[1024];
  int status;
  pid_t pid;
  char *p;
  int fd;

  snprintf(path, sizeof(path), "%s/forkmap", dir);
  CHECK((fd=open(path, O_CREAT | O_EXCL | O_RDWR, 0600)) >= 0);
  CHECK(!ftruncate(fd, size));
  CHECK(pwrite(fd, "x", 1, 70000) == 1);
  CHECK((p=mmap(0, size, PROT_READ, MAP_PRIVATE, fd, 0)) != MAP_FAILED);
  CHECK(!close(fd));
  CHECK(p[70000] == 'x');

  CHECK((pid=fork()) >= 0);
  if(!pid) {
    _exit(0);
  }
  CHECK(waitpid(pid, &status, 0) == pid);
  CHECK(WIFEXITED(status) && !WEXITSTATUS(status));

  CHECK(p[70000] == 'x');
  CHECK(!munmap(p, size));
  CHECK(!unlink(path));

  return 0;
}


// A script started without arguments, not even its own name. There is no shell to
// run it.
static int
test_exec_script(void) {
  char *argv[] = {0};
  char path[600];
  FILE *f;

  snprintf(path, sizeof(path), "%s/script", dir);
  CHECK((f=fopen(path, "w")));
  CHECK(fputs("exit 0\n", f) >= 0);
  CHECK(!fclose(f));
  CHECK(!chmod(path, 0755));
  CHECK(execvP("script", dir, argv) == -1 && errno == ENOENT);
  CHECK(!unlink(path));

  return 0;
}


// There is no other program to start, so these are about the errors.
static int
test_spawn(void) {
  posix_spawn_file_actions_t actions;
  char *argv[] = {"missing", 0};
  char buf[100];
  int status;
  pid_t pid;
  FILE *f;

  CHECK(posix_spawn(&pid, "/does/not/exist", 0, 0, argv, environ) == ENOENT);
  CHECK(posix_spawnp(&pid, "does_not_exist", 0, 0, argv, environ) == ENOENT);
  CHECK(!posix_spawn_file_actions_init(&actions));
  CHECK(!posix_spawn_file_actions_addclose(&actions, 100));
  CHECK(!posix_spawn_file_actions_addopen(&actions, 0, "/does/not/exist",
                                          O_RDONLY, 0));
  CHECK(posix_spawn(&pid, "/", &actions, 0, argv, environ) > 0);
  CHECK(!posix_spawn_file_actions_destroy(&actions));

  // no child is left behind
  CHECK(waitpid(-1, &status, WNOHANG) == -1 && errno == ECHILD);

  // see sce/config/shell_path.c in libc
  CHECK(!setenv("SHELL", "/does/not/exist", 1));
  status = system("exit 0");
  CHECK(WIFEXITED(status) && WEXITSTATUS(status) == 127);
  CHECK((f=popen("echo hello", "r")));
  CHECK(!fgets(buf, sizeof(buf), f));
  status = pclose(f);
  CHECK(WIFEXITED(status) && WEXITSTATUS(status) == 127);
  CHECK(!unsetenv("SHELL"));

  return 0;
}


static volatile sig_atomic_t nb_signals;
static volatile int handler_line;
static char altstack[65536] __attribute__((aligned(16)));
static sigjmp_buf jmpbuf;


static void
count_signal(int sig) {
  nb_signals++;
}


static void
info_handler(int sig, siginfo_t *info, void *arg) {
  ucontext_t *uc = arg;
  char *sp = __builtin_frame_address(0);

  // these are only right if ucontext_t has the layout of the kernel
  if(sig != SIGUSR1 || info->si_signo != SIGUSR1) {
    handler_line = __LINE__;
  } else if(uc->uc_mcontext.mc_len != sizeof(mcontext_t)) {
    handler_line = __LINE__;
  } else if(uc->uc_mcontext.mc_rsp <= (uintptr_t)sp ||
            uc->uc_mcontext.mc_rsp > (uintptr_t)sp + 0x10000) {
    handler_line = __LINE__;
  } else if(!sigismember(&uc->uc_sigmask, SIGUSR2)) {
    handler_line = __LINE__;
  }
  nb_signals++;
}


static int
test_signals(void) {
  struct sigaction sa = {.sa_sigaction = info_handler, .sa_flags = SA_SIGINFO};
  struct sigaction old;
  sigset_t set, oldset, pending;
  int sig;

  // the handler expects to find SIGUSR2 blocked
  sigemptyset(&set);
  sigaddset(&set, SIGUSR2);
  CHECK(!sigprocmask(SIG_BLOCK, &set, &oldset));
  CHECK(!sigaction(SIGUSR1, &sa, &old));
  nb_signals = 0;
  CHECK(!raise(SIGUSR1));
  CHECK(nb_signals == 1);
  if(handler_line) {
    return handler_line;
  }

  // a blocked signal waits
  CHECK(signal(SIGUSR2, count_signal) != SIG_ERR);
  CHECK(!raise(SIGUSR2));
  CHECK(nb_signals == 1);
  CHECK(!sigpending(&pending));
  CHECK(sigismember(&pending, SIGUSR2));
  CHECK(!sigwait(&set, &sig));
  CHECK(sig == SIGUSR2);
  CHECK(!raise(SIGUSR2));
  CHECK(sigsuspend(&oldset) == -1 && errno == EINTR);
  CHECK(nb_signals == 2);
  CHECK(!sigprocmask(SIG_SETMASK, &oldset, 0));

  signal(SIGUSR1, SIG_DFL);
  signal(SIGUSR2, SIG_DFL);

  return 0;
}


static int
test_sigpipe(void) {
  int pipefd[2];

  CHECK(!pipe(pipefd));
  CHECK(!close(pipefd[0]));
  CHECK(signal(SIGPIPE, SIG_IGN) != SIG_ERR);
  CHECK(write(pipefd[1], "x", 1) == -1 && errno == EPIPE);
  CHECK(signal(SIGPIPE, count_signal) == SIG_IGN);
  nb_signals = 0;
  CHECK(write(pipefd[1], "x", 1) == -1 && errno == EPIPE);
  CHECK(nb_signals == 1);
  CHECK(!close(pipefd[1]));
  signal(SIGPIPE, SIG_IGN);

  return 0;
}


static int
test_timers(void) {
  struct sigaction sa = {.sa_handler = count_signal};
  struct itimerval it = {.it_value = {.tv_usec = 100000}};
  struct timespec ts = {.tv_sec = 5};
  struct timespec left;

  CHECK(!sigaction(SIGALRM, &sa, 0));
  nb_signals = 0;
  CHECK(!setitimer(ITIMER_REAL, &it, 0));
  CHECK(nanosleep(&ts, &left) == -1 && errno == EINTR);
  CHECK(nb_signals == 1 && left.tv_sec == 4);
  alarm(1);
  CHECK(sleep(5) > 0);
  CHECK(nb_signals == 2);
  signal(SIGALRM, SIG_DFL);

  return 0;
}


static void*
waiting_thread(void *arg) {
  struct timespec ts = {.tv_sec = 5};

  sem_post(&sem);

  return nanosleep(&ts, 0) == -1 && errno == EINTR ? 0 : (void*)1;
}


static int
test_thread_signal(void) {
  struct sigaction sa = {.sa_handler = count_signal};
  pthread_t thread;
  void *ret;

  CHECK(!sem_init(&sem, 0, 0));
  CHECK(!sigaction(SIGUSR1, &sa, 0));
  nb_signals = 0;
  CHECK(!pthread_create(&thread, 0, waiting_thread, 0));
  while(sem_wait(&sem)) {
    CHECK(errno == EINTR);
  }
  usleep(200000);
  CHECK(!pthread_kill(thread, SIGUSR1));
  CHECK(!pthread_join(thread, &ret));
  CHECK(!ret);
  CHECK(nb_signals == 1);
  CHECK(!sem_destroy(&sem));
  signal(SIGUSR1, SIG_DFL);

  return 0;
}


static ucontext_t main_context;
static ucontext_t other_context;
static int context_steps;


static void
context_function(int a, int b) {
  context_steps = a * 10 + b;
  swapcontext(&other_context, &main_context);
  context_steps++;
}


static int
test_contexts(void) {
  char *stack = malloc(65536);

  CHECK(stack);
  CHECK(!getcontext(&other_context));
  other_context.uc_stack.ss_sp = stack;
  other_context.uc_stack.ss_size = 65536;
  other_context.uc_link = &main_context;
  makecontext(&other_context, (void(*)(void))context_function, 2, 4, 2);
  CHECK(!swapcontext(&main_context, &other_context));
  CHECK(context_steps == 42);
  CHECK(!swapcontext(&main_context, &other_context));
  CHECK(context_steps == 43);
  free(stack);

  return 0;
}


static void
altstack_handler(int sig) {
  char *sp = __builtin_frame_address(0);

  nb_signals = sp > altstack && sp < altstack + sizeof(altstack) ? 1 : 2;
}


static int
test_altstack(void) {
  struct sigaction sa = {.sa_handler = altstack_handler,
                         .sa_flags = SA_ONSTACK};
  stack_t ss = {.ss_sp = altstack, .ss_size = sizeof(altstack)};
  stack_t off = {.ss_flags = SS_DISABLE, .ss_size = sizeof(altstack)};

  CHECK(!sigaltstack(&ss, 0));
  CHECK(!sigaction(SIGUSR1, &sa, 0));
  nb_signals = 0;
  CHECK(!raise(SIGUSR1));
  CHECK(nb_signals == 1);
  CHECK(!sigaltstack(&off, 0));
  signal(SIGUSR1, SIG_DFL);

  return 0;
}


static void
segv_handler(int sig, siginfo_t *info, void *arg) {
  siglongjmp(jmpbuf, info->si_addr == (void*)0x1230 ? 1 : 2);
}


// The last one, as the console may see it as a crash.
static int
test_segfault(void) {
  struct sigaction sa = {.sa_sigaction = segv_handler,
                         .sa_flags = SA_SIGINFO};
  int * volatile bad = (int*)0x1230;
  int res;

  CHECK(!sigaction(SIGSEGV, &sa, 0));
  CHECK(!sigaction(SIGBUS, &sa, 0));
  for(int i=0; i<2; i++) { // the second one needs the signal mask back
    if(!(res=sigsetjmp(jmpbuf, 1))) {
      *bad = 1;
      return __LINE__;
    }
    CHECK(res == 1);
  }
  signal(SIGSEGV, SIG_DFL);
  signal(SIGBUS, SIG_DFL);

  return 0;
}


static int
make_dir(void) {
  char *end;

  CHECK(tmpnam(dir));
  CHECK((end=strrchr(dir, '/')));
  strcpy(end, "/sys_XXXXXX");
  CHECK(mkdtemp(dir));

  return 0;
}


int
main(int argc, char **argv) {
  sigset_t set, oldset;
  pthread_t thread;

  if(argc > 1) {
    dns_host = argv[1];
  }

  print("libc_sys_test\n");
  sigfillset(&set);
  pthread_sigmask(SIG_SETMASK, &set, &oldset);
  pthread_create(&thread, 0, watchdog, 0);
  pthread_sigmask(SIG_SETMASK, &oldset, 0);
  signal(SIGPIPE, SIG_IGN);

  run("temporary folder", make_dir);
  run("network interfaces", test_interfaces);
  run("TCP", test_tcp);
  run("connect", test_connect);
  run("UDP", test_udp);
  run("socketpair", test_socketpair);
  run("local socket", test_unix_socket);
  run("kqueue", test_kqueue);
  run("ppoll", test_ppoll);
  run("getaddrinfo", test_getaddrinfo);
  run("IPv6 names", test_ipv6_names);
  run("services and protocols", test_services);
  run("DNS", test_dns);
  run("order of addresses", test_dns_order);
  run("DNS in threads", test_dns_threads);
  run("res_query", test_res_query);
  run("HTTP", test_http);

  run("file calls", test_file_calls);
  run("fcntl", test_fcntl);
  run("dup3", test_dup3);
  run("links", test_links);
  run("many files", test_many_files);
  run("temporary files", test_temporary_files);
  run("file times", test_file_times);
  run("mmap", test_mmap);
  run("exec of a script", test_exec_script);
  rmdir(dir);

  run("syslog", test_syslog);
  run("System V semaphore", test_sysv_semaphore);
  run("system info", test_system_info);
  run("sleep", test_sleep);
  run("clock_nanosleep", test_clock_nanosleep);
  run("threads", test_threads);
  run("cancel recv and recvfrom", test_cancel_receive);
  run("thread names", test_thread_names);
  run("backtrace", test_backtrace);
  run("processes", test_processes);
  run("fork with a mapped file", test_fork_mmap);
  run("spawn", test_spawn);

  run("signals", test_signals);
  run("SIGPIPE", test_sigpipe);
  run("timers", test_timers);
  run("signal to a thread", test_thread_signal);
  run("contexts", test_contexts);
  run("signal stack", test_altstack);
  run("segfault", test_segfault);
  print("%d failed\n", failed);

  return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
