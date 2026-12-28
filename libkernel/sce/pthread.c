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

#include <pthread.h>
#include <pthread_np.h>

#define NAME_SIZE 32

void _pthread_get_name_np(pthread_t, char *, size_t);
int pthread_getname_np(pthread_t, char *);
void _malloc_thread_cleanup(void);


// A function of Sony's libkernel, which libc uses.
int
pthread_getname_np(pthread_t thread, char *name) {
  _pthread_get_name_np(thread, name, NAME_SIZE);

  return 0;
}


// Called by libthr when a thread exits. The jemalloc of libc uses a key instead.
void
_malloc_thread_cleanup(void) {
}
