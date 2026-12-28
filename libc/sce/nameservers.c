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

#include <stdint.h>
#include <string.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <netinet/in.h>
#include <arpa/nameser.h>
#include <resolv.h>

#include "res_private.h"


#define GET_DNS_INFO 2


int __sys_netcontrol(int, int, void*, size_t);

int __sce_get_nameservers(res_state statp);
int __sce_stat_resconf(const char *path, struct stat *st);


// Ask the kernel for the servers from the settings of the console. There are up to
// two, and 0 is none.
static void
get_servers(in_addr_t servers[2]) {
  in_addr_t info[10] = {0}; // starts with the two addresses

  if(__sys_netcontrol(-1, GET_DNS_INFO, info, sizeof info) < 0) {
    memset(info, 0, sizeof info);
  }
  servers[0] = info[0];
  servers[1] = info[1];
}


// Called by res_state.c instead of stat() for /etc/resolv.conf, to find out if it
// has to read that again. There is no such file, so let the time of the last change
// stand for the servers.
int
__sce_stat_resconf(const char *path, struct stat *st) {
  in_addr_t servers[2];

  get_servers(servers);
  memset(st, 0, sizeof *st);
  st->st_mtim.tv_sec = servers[0];
  st->st_mtim.tv_nsec = servers[1];

  return 0;
}


// Called by FreeBSD's res_init.c, see include/res_init.h.
int
__sce_get_nameservers(res_state statp) {
  union res_sockaddr_union addrs[2] = {0};
  in_addr_t servers[2];
  int n = 0;

  get_servers(servers);
  for(int i=0; i<2; i++) {
    if(servers[i]) {
      addrs[n].sin.sin_len = sizeof addrs[n].sin;
      addrs[n].sin.sin_family = AF_INET;
      addrs[n].sin.sin_port = htons(NAMESERVER_PORT);
      addrs[n].sin.sin_addr.s_addr = servers[i];
      n++;
    }
  }
  res_setservers(statp, addrs, n);

  // see __sce_stat_resconf()
  if(statp->_u._ext.ext) {
    statp->_u._ext.ext->conf_mtim.tv_sec = servers[0];
    statp->_u._ext.ext->conf_mtim.tv_nsec = servers[1];
  }

  return n;
}
