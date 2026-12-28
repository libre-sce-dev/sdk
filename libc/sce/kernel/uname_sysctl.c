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

#include <errno.h>
#include <string.h>

#include <sys/param.h>
#include <sys/sysctl.h>


// For uname(): the PS4 does not have hw.machine.
int
__sce_uname_sysctl(const int *name, u_int namelen, void *old, size_t *oldlen,
                   const void *new, size_t newlen) {
  int err = errno;

  if(!sysctl(name, namelen, old, oldlen, new, newlen)) {
    return 0;
  }
  if(errno == ENOENT && name[0] == CTL_HW && name[1] == HW_MACHINE) {
    strlcpy(old, MACHINE, *oldlen);
    errno = err;
    return 0;
  }

  return -1;
}
