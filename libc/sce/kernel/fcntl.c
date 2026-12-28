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

#include <fcntl.h>
#include <stdarg.h>
#include <unistd.h>

#define F_DUP2FD_CLOEXEC 18


int _dup2(int, int);
int _fcntl(int, int, ...);


// The consoles reject F_DUP2FD_CLOEXEC, which freopen() uses.
int
__sce_fcntl(int fd, int cmd, ...) {
  va_list ap;
  long arg;

  va_start(ap, cmd);
  arg = va_arg(ap, long);
  va_end(ap);

  if(cmd != F_DUP2FD_CLOEXEC) {
    return _fcntl(fd, cmd, arg);
  }
  if((fd=_dup2(fd, arg)) >= 0) {
    _fcntl(fd, F_SETFD, FD_CLOEXEC);
  }

  return fd;
}
