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
#include <nsswitch.h>
#include <stdarg.h>
#include <string.h>


int _nsdispatch(void *ret, const ns_dtab tab[], const char *database,
                const char *name, const ns_src sources[], ...);


// FreeBSD looks in /etc/nsswitch.conf for where to look up a name, and can load
// libraries for that. The consoles have neither, so use the default sources: the
// hosts file, then DNS.
int
_nsdispatch(void *ret, const ns_dtab tab[], const char *database,
            const char *name, const ns_src sources[], ...) {
  int res = NS_NOTFOUND;
  int err = errno;
  va_list ap;

  for(const ns_src *src=sources; src->name; src++) {
    for(const ns_dtab *entry=tab; entry->src; entry++) {
      if(strcmp(entry->src, src->name)) {
        continue;
      }
      va_start(ap, sources);
      res = entry->method(ret, entry->mdata, ap);
      va_end(ap);
      if(res & src->flags) {
        errno = err;
        return res;
      }
    }
  }
  errno = err;

  return res;
}


__weak_reference(_nsdispatch, nsdispatch);
