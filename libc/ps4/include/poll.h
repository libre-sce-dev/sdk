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

#ifndef _LIBC_PS4_POLL_H_
#define _LIBC_PS4_POLL_H_

#include_next <poll.h>
#include <signal.h>
#include <time.h>

/* FreeBSD 11 has this in its header. */
int ppoll(struct pollfd *, nfds_t, const struct timespec *, const sigset_t *);

#endif /* _LIBC_PS4_POLL_H_ */
