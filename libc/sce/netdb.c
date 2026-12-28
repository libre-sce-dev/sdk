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
#include <netdb.h>
#include <string.h>

#include <netinet/in.h>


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


// Per thread, as getaddrinfo() and getnameinfo() call these two.
struct servent*
getservbyname(const char *name, const char *proto) {
  static _Thread_local struct servent se;

  return find_service(name, 0, proto, &se) ? 0 : &se;
}


struct servent*
getservbyport(int port, const char *proto) {
  static _Thread_local struct servent se;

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
