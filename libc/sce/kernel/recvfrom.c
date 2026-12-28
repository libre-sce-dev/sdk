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

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/uio.h>


// Calls recvmsg() instead of the system call, as that one is a cancellation point.
// The kernel may leave out the sender when peeking with an empty buffer, so peek at one byte.
ssize_t
recvfrom(int fd, void *buf, size_t len, int flags,
         struct sockaddr * __restrict from, socklen_t * __restrict fromlen) {
  int empty_peek = !len && (flags & MSG_PEEK) && from;
  char c;
  struct iovec iov = {
    .iov_base = empty_peek ? &c : buf,
    .iov_len = empty_peek ? sizeof c : len
  };
  struct msghdr msg = {
    .msg_name = from,
    .msg_namelen = from && fromlen ? *fromlen : 0,
    .msg_iov = &iov,
    .msg_iovlen = 1
  };
  ssize_t r;

  if((r=recvmsg(fd, &msg, flags)) < 0) {
    return r;
  }
  if(from && fromlen) {
    *fromlen = msg.msg_namelen;
  }

  return empty_peek ? 0 : r;
}
