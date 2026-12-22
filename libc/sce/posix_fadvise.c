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
#include <fcntl.h>
#include <unistd.h>

#include <sys/syscall.h>


// These return the error instead of setting errno; the consoles give ENOSYS.
int
posix_fadvise(int fd, off_t offset, off_t len, int advice) {
  int res = syscall(SYS_posix_fadvise, fd, offset, len, advice);

  return res < 0 ? errno : res;
}


int
posix_fallocate(int fd, off_t offset, off_t len) {
  int res = syscall(SYS_posix_fallocate, fd, offset, len);

  return res < 0 ? errno : res;
}
