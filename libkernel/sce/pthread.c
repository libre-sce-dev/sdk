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
#include <limits.h>
#include <pthread.h>
#include <pthread_np.h>
#include <sched.h>

#include <sys/types.h>
#include <link.h>


// There are no threads in static programs yet: these are the functions that are
// not in FreeBSD's _pthread_stubs.c, except for pthread_create(), so that a program
// that needs threads does not link.


static struct {
  int used;
  const void *value;
} keys[PTHREAD_KEYS_MAX];


// Those in _pthread_stubs.c always fail, but jemalloc needs a key. The destructors
// are for threads that end, and never run.
int
pthread_key_create(pthread_key_t *key, void (*destructor)(void *)) {
  for(int i=0; i<PTHREAD_KEYS_MAX; i++) {
    if(!keys[i].used) {
      keys[i].used = 1;
      keys[i].value = 0;
      *key = i;
      return 0;
    }
  }

  return EAGAIN;
}


int
pthread_key_delete(pthread_key_t key) {
  if(key < 0 || key >= PTHREAD_KEYS_MAX || !keys[key].used) {
    return EINVAL;
  }
  keys[key].used = 0;

  return 0;
}


int
pthread_setspecific(pthread_key_t key, const void *value) {
  if(key < 0 || key >= PTHREAD_KEYS_MAX || !keys[key].used) {
    return EINVAL;
  }
  keys[key].value = value;

  return 0;
}


void*
pthread_getspecific(pthread_key_t key) {
  if(key < 0 || key >= PTHREAD_KEYS_MAX || !keys[key].used) {
    return 0;
  }

  return (void*)keys[key].value;
}


// The one in _pthread_stubs.c does not call the function.
int
pthread_once(pthread_once_t *once, void (*init)(void)) {
  if(once->state == PTHREAD_NEEDS_INIT) {
    once->state = PTHREAD_DONE_INIT;
    init();
  }

  return 0;
}


int
pthread_mutex_timedlock(pthread_mutex_t *mutex, const struct timespec *time) {
  return pthread_mutex_lock(mutex);
}


void
pthread_yield(void) {
  sched_yield();
}


int
pthread_getname_np(pthread_t thread, char *name) {
  return ENOSYS;
}


// Called by libc when a library is unloaded.
void
__pthread_cxa_finalize(struct dl_phdr_info *info) {
}
