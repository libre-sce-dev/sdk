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

#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/nameser.h>
#include <resolv.h>


#define GET_DNS_INFO 2


int __sys_netcontrol(int, int, void*, size_t);

int __sce_get_nameservers(res_state statp);


// Called by FreeBSD's res_init.c, see include/res_init.h. There is no
// /etc/resolv.conf, the kernel has the servers from the settings of the console.
int
__sce_get_nameservers(res_state statp) {
  union res_sockaddr_union servers[2] = {0};
  in_addr_t info[10] = {0}; // starts with two addresses, 0 if there is none
  int n = 0;

  if(__sys_netcontrol(-1, GET_DNS_INFO, info, sizeof info) >= 0) {
    for(int i=0; i<2; i++) {
      if(info[i]) {
        servers[n].sin.sin_len = sizeof servers[n].sin;
        servers[n].sin.sin_family = AF_INET;
        servers[n].sin.sin_port = htons(NAMESERVER_PORT);
        servers[n].sin.sin_addr.s_addr = info[i];
        n++;
      }
    }
  }

  res_setservers(statp, servers, n);

  return n;
}
