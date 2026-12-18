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

#ifndef _LIBC_PRIVATE_H_
#define _LIBC_PRIVATE_H_

#include <paths.h>
#include <stdlib.h>

#include <sys/types.h>
#include <sys/syscall.h>

// Stands in for FreeBSD's, so that its sources need few changes.

struct msghdr;

extern int __isthreaded;

long __syscall(long n, ...);
int _execvpe(const char *, char * const *, char * const *);

// FreeBSD has these twice, as libthr interposes them, but libkernel has only one of each.
#define __libc_sigaction   _sigaction
#define __libc_sigprocmask _sigprocmask
#define __sys_sigprocmask  _sigprocmask

// libkernel does not have these two with an underscore.
#define _pthread_mutex_lock   pthread_mutex_lock
#define _pthread_mutex_unlock pthread_mutex_unlock

// There is no /bin/sh, so the functions that run a shell use $SHELL, if set.
static inline const char *
__shell_path(void) {
  const char *path = getenv("SHELL");

  return path && *path ? path : _PATH_BSHELL;
}

static inline ssize_t
__sys_recvmsg(int fd, struct msghdr *msg, int flags) {
#ifdef __ORBIS__
  flags &= ~0x80000; /* MSG_WAITFORONE, unknown to the FreeBSD 9 kernel */
#endif
  return __syscall(SYS_recvmsg, fd, msg, flags);
}

static inline ssize_t
__sys_sendmsg(int fd, const struct msghdr *msg, int flags) {
  return __syscall(SYS_sendmsg, fd, msg, flags);
}

#endif /* _LIBC_PRIVATE_H_ */
