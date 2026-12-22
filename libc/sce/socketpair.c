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


int __sys_socketpair(int, int, int, int *);


// The PS4 rejects SOCK_CLOEXEC and SOCK_NONBLOCK, and the PS5 ignores SOCK_CLOEXEC.
int
socketpair(int domain, int type, int protocol, int sv[2]) {
  int err;
  int fd[2];

  if(__sys_socketpair(domain, type & ~(SOCK_CLOEXEC | SOCK_NONBLOCK),
                      protocol, fd)) {
    return -1;
  }

  if(((type & SOCK_CLOEXEC) && (fcntl(fd[0], F_SETFD, FD_CLOEXEC) == -1 ||
                                fcntl(fd[1], F_SETFD, FD_CLOEXEC) == -1)) ||
     ((type & SOCK_NONBLOCK) && (fcntl(fd[0], F_SETFL, O_NONBLOCK) == -1 ||
                                 fcntl(fd[1], F_SETFL, O_NONBLOCK) == -1))) {
    err = errno;
    close(fd[0]);
    close(fd[1]);
    errno = err;
    return -1;
  }

  sv[0] = fd[0];
  sv[1] = fd[1];

  return 0;
}
