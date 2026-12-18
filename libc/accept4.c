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
#include <fcntl.h>
#include <unistd.h>

#include <sys/socket.h>


int
accept4(int s, struct sockaddr *addr, socklen_t *addrlen, int flags) {
  int err;
  int fl;
  int fd;

  if(flags & ~(SOCK_CLOEXEC | SOCK_NONBLOCK)) {
    errno = EINVAL;
    return -1;
  }

  if((fd=accept(s, addr, addrlen)) < 0) {
    return -1;
  }

  if((flags & SOCK_CLOEXEC) && fcntl(fd, F_SETFD, FD_CLOEXEC) == -1) {
    goto fail;
  }

  // unlike on Linux, the new socket inherits O_NONBLOCK from s
  if((fl=fcntl(fd, F_GETFL)) == -1) {
    goto fail;
  }
  fl = (flags & SOCK_NONBLOCK) ? (fl | O_NONBLOCK) : (fl & ~O_NONBLOCK);
  if(fcntl(fd, F_SETFL, fl) == -1) {
    goto fail;
  }

  return fd;

 fail:
  err = errno;
  close(fd);
  errno = err;
  return -1;
}
