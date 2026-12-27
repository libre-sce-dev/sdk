/* Prints what the kernel says about the failures of libc_sys_test. */

#include <errno.h>
#include <fcntl.h>
#include <ifaddrs.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <arpa/inet.h>
#include <net/if.h>
#include <net/route.h>
#include <netinet/in.h>
#include <sys/param.h>
#include <sys/cpuset.h>
#include <sys/ioctl.h>
#include <sys/mount.h>
#include <sys/socket.h>
#include <sys/sysctl.h>
#include <sys/un.h>
#include <sys/wait.h>

extern char **environ;


static void
show_children(const char *when) {
  int status = 0;
  pid_t pid;

  errno = 0;
  pid = waitpid(-1, &status, WNOHANG);
  printf("children %s: waitpid %d status 0x%x errno %d\n", when, (int)pid,
         status, errno);
}


static void
show_spawn(void) {
  char *argv[] = {"missing", 0};
  pid_t pid = -5;
  pid_t child;
  int status = 0;
  int err;

  show_children("at the start");
  if(!(child=fork())) {
    _exit(3);
  }
  pid = waitpid(child, &status, 0);
  printf("fork %d waitpid %d status 0x%x\n", (int)child, (int)pid, status);
  show_children("after fork");
  err = posix_spawn(&pid, "/does/not/exist", 0, 0, argv, environ);
  printf("posix_spawn %d\n", err);
  show_children("after posix_spawn");
  sleep(1);
  show_children("a second later");
}


static void
show_affinity(void) {
  unsigned char set[128];

  for(int size=4; size<=128; size*=2) {
    memset(set, 0, sizeof(set));
    errno = 0;
    printf("cpuset of %d bytes: %d errno %d", size,
           cpuset_getaffinity(CPU_LEVEL_WHICH, CPU_WHICH_PID, -1, size,
                              (cpuset_t*)set), errno);
    printf(" %02x %02x %02x %02x\n", set[0], set[1], set[2], set[3]);
  }
}


static void
show_messages(const char *name, int what) {
  int mib[6] = {CTL_NET, PF_ROUTE, 0, 0, what, 0};
  size_t size = 0;
  int messages = 0;
  unsigned char *buf;
  size_t len;

  errno = 0;
  printf("%s: %d", name, sysctl(mib, 6, 0, &size, 0, 0));
  printf(" size %zu errno %d\n", size, errno);
  if(!size || !(buf=calloc(1, size))) {
    return;
  }
  errno = 0;
  printf("  %d", sysctl(mib, 6, buf, &size, 0, 0));
  printf(" size %zu errno %d\n", size, errno);
  for(size_t i=0; i + 4 <= size && messages < 6; i+=len, messages++) {
    len = buf[i] | buf[i + 1] << 8;
    printf("  at %zu: length %zu version %d type 0x%x", i, len, buf[i + 2],
           buf[i + 3]);
    for(size_t j=0; j<len && i+j<size && j<256; j++) {
      printf("%s%02x", j % 32 ? (j % 4 ? "" : " ") : "\n    ", buf[i + j]);
    }
    printf("\n");
    if(len < 4) {
      break;
    }
  }
  free(buf);
}


static void
show_interfaces(void) {
  struct ifaddrs *ifaddrs = 0;
  struct ifconf ifc;
  char buf[4096];
  int fd;

  errno = 0;
  printf("getifaddrs %d", getifaddrs(&ifaddrs));
  printf(" errno %d\n", errno);
  for(struct ifaddrs *ifa=ifaddrs; ifa; ifa=ifa->ifa_next) {
    printf("  %s flags 0x%x family %d\n", ifa->ifa_name, ifa->ifa_flags,
           ifa->ifa_addr ? ifa->ifa_addr->sa_family : -1);
  }
  show_messages("NET_RT_IFLIST", NET_RT_IFLIST);
  show_messages("NET_RT_IFLISTL", NET_RT_IFLISTL);

  // an older way to ask
  memset(buf, 0, sizeof(buf));
  ifc.ifc_len = sizeof(buf);
  ifc.ifc_buf = buf;
  fd = socket(AF_INET, SOCK_DGRAM, 0);
  errno = 0;
  printf("SIOCGIFCONF %d", ioctl(fd, SIOCGIFCONF, &ifc));
  printf(" errno %d length %d\n", errno, ifc.ifc_len);
  for(int i=0; i<ifc.ifc_len && i<200; i++) {
    printf("%s%02x", i % 32 ? (i % 4 ? "" : " ") : "\n    ",
           (unsigned char)buf[i]);
  }
  printf("\n");
  close(fd);
}


static void
show_local_sockets(void) {
  static const char *const dirs[] = {"/user/temp", "/user/temp/common_temp",
                                     "/data", "/tmp", "/system_tmp", "."};

  for(int i=0; i<sizeof(dirs) / sizeof(dirs[0]); i++) {
    struct sockaddr_un sun = {.sun_family = AF_UNIX};
    struct statfs st;
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);

    snprintf(sun.sun_path, sizeof(sun.sun_path), "%s/diag_%d", dirs[i],
             (int)getpid());
    sun.sun_len = SUN_LEN(&sun);
    errno = 0;
    printf("local socket in %s", dirs[i]);
    if(statfs(dirs[i], &st)) {
      printf(": no such folder, errno %d\n", errno);
    } else {
      printf(" (%s): %d", st.f_fstypename,
             bind(fd, (struct sockaddr*)&sun, sizeof(sun)));
      printf(" errno %d\n", errno);
      unlink(sun.sun_path);
    }
    close(fd);
  }
}


int
main(void) {
  setvbuf(stdout, 0, _IOLBF, 0);
  show_spawn();
  show_affinity();
  show_local_sockets();
  show_interfaces();
  printf("done\n");

  return 0;
}
