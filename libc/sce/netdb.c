/* Copyright (C) 2024 John Törnblom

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

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>

#include <arpa/inet.h>
#include <arpa/nameser.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netdb.h>
#include <netinet/in.h>
#include <resolv.h>


void __h_errno_set(res_state res, int err);


static const char *const errlist[] = {
  "Success",
  "Address family for hostname not supported",
  "Temporary failure in name resolution",
  "Invalid value for ai_flags",
  "Non-recoverable failure in name resolution",
  "ai_family not supported",
  "Memory allocation failure",
  "No address associated with hostname",
  "hostname nor servname provided, or not known",
  "servname not supported for ai_socktype",
  "ai_socktype not supported",
  "System error returned in errno",
  "Invalid value for hints",
  "Resolved protocol is unknown",
  "Argument buffer overflow"
};


static char *no_aliases[] = {0};


// in place of /etc/protocols
static struct protoent protocols[] = {
  {"ip", (char*[]){"IP", 0}, IPPROTO_IP},
  {"icmp", (char*[]){"ICMP", 0}, IPPROTO_ICMP},
  {"tcp", (char*[]){"TCP", 0}, IPPROTO_TCP},
  {"udp", (char*[]){"UDP", 0}, IPPROTO_UDP},
  {"ipv6", (char*[]){"IPV6", 0}, IPPROTO_IPV6},
  {0, 0, 0}
};


// in place of /etc/services
static const struct {
  const char *name;
  int port;
} services[] = {
  {"ftp", 21},
  {"ssh", 22},
  {"telnet", 23},
  {"domain", 53},
  {"http", 80},
  {"ntp", 123},
  {"https", 443},
  {0, 0}
};


const char*
gai_strerror(int err) {
  static char buf[50];

  if(0 <= err && err < EAI_MAX) {
    return errlist[err];
  }

  snprintf(buf, sizeof buf, "Unknown network error code 0x%08x", err);

  return buf;
}


const char*
hstrerror(int herr) {
  static const char *const list[] = {
    "Resolver Error 0 (no error)",
    "Unknown host",
    "Host name lookup failure",
    "Unknown server error",
    "No address associated with name"
  };

  if(herr < 0) {
    return "Resolver internal error";
  }

  return herr <= NO_DATA ? list[herr] : "Unknown resolver error";
}


int*
__h_errno(void) {
  static _Thread_local int err;

  return &err;
}


// Called by FreeBSD's resolver.
void
__h_errno_set(res_state res, int err) {
  h_errno = res->res_h_errno = err;
}


// Look up the address of host, or with reverse set, the host of addr.
static int
resolve(int reverse, in_addr_t *addr, char *host, size_t size) {
  int type = reverse ? ns_t_ptr : ns_t_a;
  const uint8_t *ip = (const uint8_t*)addr;
  struct __res_state state = {0};
  unsigned char answer[4096];
  char name[32];
  ns_msg msg;
  ns_rr rr;
  int len;
  int err;

  if(reverse) {
    snprintf(name, sizeof name, "%d.%d.%d.%d.in-addr.arpa", ip[3], ip[2], ip[1],
             ip[0]);
  }

  if(res_ninit(&state)) {
    res_ndestroy(&state);
    return NO_RECOVERY;
  }
  len = res_nquery(&state, reverse ? name : host, ns_c_in, type, answer,
                   sizeof answer);
  err = state.res_h_errno;
  res_ndestroy(&state);

  if(len < 0) {
    return err > 0 ? err : NO_RECOVERY;
  }
  if(len > sizeof answer || ns_initparse(answer, len, &msg)) {
    return NO_RECOVERY;
  }

  // there may be aliases before the record
  for(int i=0; i<ns_msg_count(msg, ns_s_an); i++) {
    if(ns_parserr(&msg, ns_s_an, i, &rr)) {
      return NO_RECOVERY;
    }
    if(ns_rr_type(rr) != type) {
      continue;
    }
    if(reverse) {
      return ns_name_uncompress(ns_msg_base(msg), ns_msg_end(msg),
                                ns_rr_rdata(rr), host, size) < 0 ? NO_RECOVERY : 0;
    }
    if(ns_rr_rdlen(rr) == sizeof *addr) {
      memcpy(addr, ns_rr_rdata(rr), sizeof *addr);
      return 0;
    }
  }

  return NO_DATA;
}


// Look up an address without asking a server.
static int
resolve_local(const char *host, in_addr_t *addr) {
  struct in_addr in;

  if(inet_aton(host, &in)) {
    *addr = in.s_addr;
    return 0;
  }
  if(!strcmp(host, "localhost")) {
    *addr = htonl(INADDR_LOOPBACK);
    return 0;
  }

  return -1;
}


static int
resolve_host(const char *host, in_addr_t *addr) {
  if(!resolve_local(host, addr)) {
    return 0;
  }
  return resolve(0, addr, (char*)host, 0);
}


// Whether there is a network interface with an IPv4 address, for AI_ADDRCONFIG.
static int
have_inet(void) {
  struct ifaddrs *ifaddrs;
  struct sockaddr_in *sin;
  int found = 0;

  if(getifaddrs(&ifaddrs)) {
    return 0;
  }

  for(struct ifaddrs *ifa=ifaddrs; ifa && !found; ifa=ifa->ifa_next) {
    sin = (struct sockaddr_in*)ifa->ifa_addr;
    found = sin && (ifa->ifa_flags & IFF_UP) && sin->sin_family == AF_INET &&
      sin->sin_addr.s_addr != htonl(INADDR_LOOPBACK);
  }
  freeifaddrs(ifaddrs);

  return found;
}


struct hostent*
gethostbyaddr(const void* addr, socklen_t len, int type) {
  static struct in_addr inaddr;
  static char host[NI_MAXHOST];
  static char* addr_list[] = {(char*)&inaddr, 0};
  static struct hostent h = {host, no_aliases, AF_INET, sizeof inaddr, addr_list};

  int err;

  if(type != AF_INET || len != sizeof inaddr) {
    h_errno = NO_RECOVERY;
    return 0;
  }

  memcpy(&inaddr, addr, sizeof inaddr);

  if((err=resolve(1, &inaddr.s_addr, host, sizeof host))) {
    h_errno = err;
    return 0;
  }

  return &h;
}


int
gethostbyname_r(const char *name, struct hostent *ret, char *buf, size_t buflen,
                struct hostent **result, int *h_errnop) {
  struct {
    char *addr_list[2];
    struct in_addr addr;
    char name[];
  } *data;
  size_t pad = -(uintptr_t)buf % sizeof(char*);
  int err;

  *result = 0;

  if(buflen < pad + sizeof *data + strlen(name) + 1) {
    if(h_errnop) {
      *h_errnop = NETDB_INTERNAL;
    }
    return ERANGE;
  }
  data = (void*)(buf + pad);

  if((err=resolve_host(name, &data->addr.s_addr))) {
    if(h_errnop) {
      *h_errnop = err;
    }
    return err;
  }

  strcpy(data->name, name);
  data->addr_list[0] = (char*)&data->addr;
  data->addr_list[1] = 0;

  ret->h_name = data->name;
  ret->h_aliases = no_aliases;
  ret->h_addrtype = AF_INET;
  ret->h_length = sizeof data->addr;
  ret->h_addr_list = data->addr_list;
  *result = ret;

  return 0;
}


struct hostent*
gethostbyname(const char *name) {
  static struct hostent h;
  static char buf[NI_MAXHOST + 64];
  struct hostent *result;

  gethostbyname_r(name, &h, buf, sizeof buf, &result, &h_errno);

  return result;
}


// Find a service by its name, or by its port in host byte order.
static int
find_service(const char *name, int port, const char *proto, struct servent *se) {
  if(proto && strcmp(proto, "tcp") && strcmp(proto, "udp")) {
    return -1;
  }

  for(int i=0; services[i].name; i++) {
    if(name ? !strcmp(name, services[i].name) : port == services[i].port) {
      se->s_name = (char*)services[i].name;
      se->s_aliases = no_aliases;
      se->s_port = htons(services[i].port);
      se->s_proto = proto && !strcmp(proto, "udp") ? "udp" : "tcp";
      return 0;
    }
  }

  return -1;
}


int
getservbyname_r(const char *name, const char *proto, struct servent *se,
                char *buf, size_t buflen, struct servent **res) {
  *res = find_service(name, 0, proto, se) ? 0 : se;

  return *res ? 0 : ENOENT;
}


int
getservbyport_r(int port, const char *proto, struct servent *se, char *buf,
                size_t buflen, struct servent **res) {
  *res = find_service(0, ntohs(port), proto, se) ? 0 : se;

  return *res ? 0 : ENOENT;
}


struct servent*
getservbyname(const char *name, const char *proto) {
  static struct servent se;

  return find_service(name, 0, proto, &se) ? 0 : &se;
}


struct servent*
getservbyport(int port, const char *proto) {
  static struct servent se;

  return find_service(0, ntohs(port), proto, &se) ? 0 : &se;
}


struct protoent*
getprotobyname(const char *name) {
  if(!name) {
    return 0;
  }

  for(struct protoent *p=protocols; p->p_name; p++) {
    if(!strcmp(name, p->p_name) || !strcmp(name, p->p_aliases[0])) {
      return p;
    }
  }

  return 0;
}


struct protoent*
getprotobynumber(int proto) {
  for(struct protoent *p=protocols; p->p_name; p++) {
    if(p->p_proto == proto) {
      return p;
    }
  }

  return 0;
}


int
getnameinfo(const struct sockaddr *sa, socklen_t salen, char *hostname,
	    size_t hostlen, char *servname, size_t servlen, int flags) {
  struct sockaddr_in *sin = (struct sockaddr_in *)sa;
  struct servent se;
  int numeric = flags & NI_NUMERICHOST;

  if(!hostlen) {
    hostname = 0;
  }
  if(!servlen) {
    servname = 0;
  }
  if(!hostname && !servname) {
    return EAI_NONAME;
  }
  if(sa->sa_family != AF_INET || salen < sizeof *sin) {
    return EAI_FAMILY;
  }

  if(hostname && !numeric &&
     resolve(1, &sin->sin_addr.s_addr, hostname, hostlen)) {
    if(flags & NI_NAMEREQD) {
      return EAI_NONAME;
    }
    numeric = 1;
  }
  if(hostname && numeric &&
     !inet_ntop(AF_INET, &sin->sin_addr, hostname, hostlen)) {
    return errno == ENOSPC ? EAI_OVERFLOW : EAI_SYSTEM;
  }

  if(servname) {
    if(!(flags & NI_NUMERICSERV) &&
       !find_service(0, ntohs(sin->sin_port), 0, &se)) {
      if(strlcpy(servname, se.s_name, servlen) >= servlen) {
        return EAI_OVERFLOW;
      }
    } else if(snprintf(servname, servlen, "%d", ntohs(sin->sin_port)) >= servlen) {
      return EAI_OVERFLOW;
    }
  }

  return 0;
}


// Parse the name or number of a service, into a port in network byte order.
static int
parse_service(const char *servname, int flags, in_port_t *port) {
  struct servent se;
  char *end;
  long num;

  num = strtol(servname, &end, 10);
  if(end != servname && !*end) {
    *port = htons(num);
    return num < 0 || num > 65535 ? EAI_SERVICE : 0;
  }

  if(flags & AI_NUMERICSERV) {
    return EAI_NONAME;
  }
  if(find_service(servname, 0, 0, &se)) {
    return EAI_SERVICE;
  }
  *port = se.s_port;

  return 0;
}


int
getaddrinfo(const char *hostname, const char *servname,
	    const struct addrinfo *hints, struct addrinfo **res) {
  static const struct addrinfo no_hints = {.ai_flags = AI_ADDRCONFIG};
  struct sockaddr_in *sin;
  struct addrinfo *info;
  in_addr_t addr;
  in_port_t port = 0;
  int socktype;
  int protocol;
  int err;

  if(!hostname && !servname) {
    return EAI_NONAME;
  }

  if(!hints) {
    hints = &no_hints;
  }
  if(hints->ai_addrlen || hints->ai_canonname || hints->ai_addr ||
     hints->ai_next) {
    return EAI_BADHINTS;
  }
  if((hints->ai_flags & ~AI_MASK) ||
     ((hints->ai_flags & AI_CANONNAME) && !hostname)) {
    return EAI_BADFLAGS;
  }
  if(hints->ai_family != PF_UNSPEC && hints->ai_family != PF_INET) {
    return EAI_FAMILY;
  }

  socktype = hints->ai_socktype;
  if(socktype && socktype != SOCK_STREAM && socktype != SOCK_DGRAM &&
     socktype != SOCK_RAW) {
    return EAI_SOCKTYPE;
  }
  protocol = hints->ai_protocol;
  if(protocol && protocol != IPPROTO_TCP && protocol != IPPROTO_UDP &&
     protocol != IPPROTO_ICMP) {
    return EAI_PROTOCOL;
  }

  // derive the one that is not given from the other
  if(!socktype) {
    socktype = protocol == IPPROTO_UDP ? SOCK_DGRAM :
      protocol == IPPROTO_ICMP ? SOCK_RAW : SOCK_STREAM;
  }
  if(!protocol) {
    protocol = socktype == SOCK_DGRAM ? IPPROTO_UDP :
      socktype == SOCK_RAW ? IPPROTO_ICMP : IPPROTO_TCP;
  }

  if(servname && (err=parse_service(servname, hints->ai_flags, &port))) {
    return err;
  }

  if(!hostname) {
    addr = htonl(hints->ai_flags & AI_PASSIVE ? INADDR_ANY : INADDR_LOOPBACK);
  } else if(hints->ai_flags & AI_NUMERICHOST) {
    if(!inet_aton(hostname, (struct in_addr*)&addr)) {
      return EAI_NONAME;
    }
  } else if(resolve_local(hostname, &addr)) {
    if((hints->ai_flags & AI_ADDRCONFIG) && !have_inet()) {
      return EAI_FAIL;
    }
    if((err=resolve(0, &addr, (char*)hostname, 0))) {
      return err == TRY_AGAIN ? EAI_AGAIN :
        err == NO_RECOVERY ? EAI_FAIL : EAI_NONAME;
    }
  }

  if(!(info=calloc(1, sizeof *info)) || !(sin=calloc(1, sizeof *sin))) {
    free(info);
    return EAI_MEMORY;
  }

  sin->sin_len = sizeof *sin;
  sin->sin_family = AF_INET;
  sin->sin_port = port;
  sin->sin_addr.s_addr = addr;

  info->ai_flags = hints->ai_flags;
  info->ai_family = AF_INET;
  info->ai_socktype = socktype;
  info->ai_protocol = protocol;
  info->ai_addrlen = sizeof *sin;
  info->ai_addr = (struct sockaddr*)sin;

  // the real name of an alias is not looked up
  if((hints->ai_flags & AI_CANONNAME) && !(info->ai_canonname=strdup(hostname))) {
    freeaddrinfo(info);
    return EAI_MEMORY;
  }

  *res = info;

  return 0;
}


void
freeaddrinfo(struct addrinfo *res) {
  struct addrinfo *next;

  while(res) {
    next = res->ai_next;
    free(res->ai_canonname);
    free(res->ai_addr);
    free(res);
    res = next;
  }
}
