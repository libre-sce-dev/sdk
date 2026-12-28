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
#include <pthread.h>
#include <sched.h>
#include <signal.h>

#include <sys/socket.h>

#include "libc_private.h"
#include "spinlock.h"

#define SLOT(name, fn) [INTERPOS_##name] = (interpos_func_t)fn


int _fcntl(int, int, ...);
int _sigaction(int, const struct sigaction *, struct sigaction *);
int _sigprocmask(int, const sigset_t *, sigset_t *);
int _sigsuspend(const sigset_t *);


int
__libc_sigaction(int sig, const struct sigaction *act, struct sigaction *old) {
  return _sigaction(sig, act, old);
}


int
__libc_sigprocmask(int how, const sigset_t *set, sigset_t *old) {
  return _sigprocmask(how, set, old);
}


int
__libc_sigsuspend(const sigset_t *set) {
  return _sigsuspend(set);
}


// This one, and the two below, are weak, as static programs have those of libthr.
void __attribute__((weak))
_spinlock(spinlock_t *lock) {
  while(__atomic_exchange_n(&lock->spare1, 1, __ATOMIC_ACQUIRE)) {
    sched_yield();
  }
}


void __attribute__((weak))
_spinunlock(spinlock_t *lock) {
  __atomic_store_n(&lock->spare1, 0, __ATOMIC_RELEASE);
}


// libkernel allocates its mutexes itself, so it needs no callback for that.
int __attribute__((weak))
_pthread_mutex_init_calloc_cb(pthread_mutex_t *mutex,
                              void *(calloc_cb)(size_t, size_t)) {
  return pthread_mutex_init(mutex, 0);
}


// On FreeBSD, libthr puts its functions in here. Only what the sources of
// libc look up is needed.
interpos_func_t __libc_interposing[INTERPOS_MAX] = {
  SLOT(system, __libc_system),
  SLOT(tcdrain, __libc_tcdrain),
  SLOT(fcntl, _fcntl),
  SLOT(recvfrom, recvfrom),
  SLOT(spinlock, _spinlock),
  SLOT(spinunlock, _spinunlock),
  SLOT(_pthread_mutex_init_calloc_cb, _pthread_mutex_init_calloc_cb),
};


interpos_func_t*
__libc_interposing_slot(int interposno) {
  return &__libc_interposing[interposno];
}
