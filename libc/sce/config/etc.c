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

#include <netdb.h>
#include <stdio.h>
#include <string.h>


FILE* __sce_fopen_etc(const char *path, const char *mode);


// The consoles do not have these files, so this is what is in them.
static const struct {
  const char *path;
  const char *text;
} files[] = {
  {_PATH_HOSTS,
   "127.0.0.1 localhost\n"
   "::1 localhost\n"},

  {_PATH_PROTOCOLS,
   "ip 0 IP\n"
   "icmp 1 ICMP\n"
   "tcp 6 TCP\n"
   "udp 17 UDP\n"
   "ipv6 41 IPV6\n"},

  {_PATH_SERVICES,
   "ftp 21/tcp\n"
   "ftp 21/udp\n"
   "ssh 22/tcp\n"
   "ssh 22/udp\n"
   "telnet 23/tcp\n"
   "telnet 23/udp\n"
   "domain 53/tcp\n"
   "domain 53/udp\n"
   "http 80/tcp\n"
   "http 80/udp\n"
   "ntp 123/tcp\n"
   "ntp 123/udp\n"
   "https 443/tcp\n"
   "https 443/udp\n"},
};


// Called instead of fopen(), see include/etc.h. A file that does exist is used.
FILE*
__sce_fopen_etc(const char *path, const char *mode) {
  FILE *f;

  if((f=fopen(path, mode))) {
    return f;
  }

  for(size_t i=0; i<sizeof(files) / sizeof(files[0]); i++) {
    if(!strcmp(path, files[i].path)) {
      return fmemopen((char*)files[i].text, strlen(files[i].text), "r");
    }
  }

  return 0;
}
