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


// The consoles do not have this system call, so paths relative to a folder fail.
ssize_t
readlinkat(int fd, const char *restrict path, char *restrict buf, size_t size) {
  ssize_t res = __syscall(SYS_readlinkat, fd, path, buf, size);

  if(res < 0 && errno == ENOSYS && (fd == AT_FDCWD || path[0] == '/')) {
    return readlink(path, buf, size);
  }

  return res;
}
