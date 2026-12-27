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


int __sys_socket(int, int, int);


// The PS4 rejects SOCK_CLOEXEC and SOCK_NONBLOCK, and the PS5 ignores SOCK_CLOEXEC.
int
__sce_socket(int domain, int type, int protocol) {
  int err;
  int fd;

  if((fd=__sys_socket(domain, type & ~(SOCK_CLOEXEC | SOCK_NONBLOCK),
                      protocol)) < 0) {
    return -1;
  }

  if(((type & SOCK_CLOEXEC) && fcntl(fd, F_SETFD, FD_CLOEXEC) == -1) ||
     ((type & SOCK_NONBLOCK) && fcntl(fd, F_SETFL, O_NONBLOCK) == -1)) {
    err = errno;
    close(fd);
    errno = err;
    return -1;
  }

  return fd;
}


// A program may have a socket() of its own, which if_nametoindex() is not to use.
int
socket(int domain, int type, int protocol) {
  return __sce_socket(domain, type, protocol);
}
