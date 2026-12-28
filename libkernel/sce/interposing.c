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
#include <sys/event.h>
#include <sys/mman.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <poll.h>
#include <signal.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

#include "libc_private.h"

#define SLOT(name) [INTERPOS_##name] = (interpos_func_t)__sys_##name


int __sys_sigwait(const sigset_t *, int *);

interpos_func_t *__libkernel_interposing_slot(int);


// What FreeBSD's files in here look up, until libthr puts its own functions in. The
// table of libc is for the functions of libc itself, see
// libc/sce/runtime/interposing.c.
interpos_func_t __libkernel_interposing[INTERPOS_MAX] = {
  SLOT(accept),
  SLOT(close),
  SLOT(connect),
  SLOT(fcntl),
  SLOT(fsync),
  SLOT(kevent),
  SLOT(msync),
  SLOT(nanosleep),
  SLOT(openat),
  SLOT(poll),
  SLOT(pselect),
  SLOT(read),
  SLOT(readv),
  SLOT(recvfrom),
  SLOT(recvmsg),
  SLOT(select),
  SLOT(sendmsg),
  SLOT(sendto),
  SLOT(setcontext),
  SLOT(sigaction),
  SLOT(sigprocmask),
  SLOT(sigsuspend),
  SLOT(sigtimedwait),
  SLOT(sigwait),
  SLOT(sigwaitinfo),
  SLOT(swapcontext),
  SLOT(wait4),
  SLOT(write),
  SLOT(writev),
};


interpos_func_t*
__libkernel_interposing_slot(int interposno) {
  return &__libkernel_interposing[interposno];
}


// libc calls these for its own functions, such as signal(). libthr has to know of
// the handlers. _sigsuspend() is in libthr.

int
_sigaction(int sig, const struct sigaction *act, struct sigaction *old) {
  return sigaction(sig, act, old);
}


int
_sigprocmask(int how, const sigset_t *set, sigset_t *old) {
  return sigprocmask(how, set, old);
}
