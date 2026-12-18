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

#ifndef _LIBC_PS4_SYS_SOCKET_H_
#define _LIBC_PS4_SYS_SOCKET_H_

#include_next <sys/socket.h>

// FreeBSD 11 has these in its header.
struct mmsghdr {
  struct msghdr msg_hdr; /* message header */
  ssize_t       msg_len; /* message length */
};

#ifndef MSG_WAITFORONE
#define MSG_WAITFORONE 0x80000
#endif

/* The PS4 does not have this flag. */
#ifndef SOCK_CLOEXEC
#define SOCK_CLOEXEC 0
#endif

#endif /* _LIBC_PS4_SYS_SOCKET_H_ */
