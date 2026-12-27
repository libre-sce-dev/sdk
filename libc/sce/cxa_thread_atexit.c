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
#include <pthread.h>

#include "libc_private.h"


// FreeBSD's version, renamed in the makefile.
int __cxa_thread_atexit_real(void (*fn)(void*), void *arg, void *dso);

static pthread_key_t key;
static pthread_once_t once = PTHREAD_ONCE_INIT;
static int key_error;


static void
on_thread_exit(void *arg) {
  __cxa_thread_call_dtors();
}


static void
create_key(void) {
  key_error = pthread_key_create(&key, on_thread_exit);
}


// libthr runs the destructors of thread_local variables when a thread exits, but
// libkernel does not, so do it from the destructor of a key.
int
__cxa_thread_atexit_hidden(void (*fn)(void*), void *arg, void *dso) {
  pthread_once(&once, create_key);
  if(key_error || pthread_setspecific(key, &key)) {
    errno = ENOMEM;
    return -1;
  }

  return __cxa_thread_atexit_real(fn, arg, dso);
}


int
__cxa_thread_atexit_impl(void (*fn)(void*), void *arg, void *dso) {
  return __cxa_thread_atexit_hidden(fn, arg, dso);
}
