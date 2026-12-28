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

#include <stddef.h>
#include <string.h>

// libthr keeps its threads, mutexes and so on in memory of its own, from mmap().
// So does tls.c. It cannot come from the malloc() of libc:
//
//  - That calls pthread_self(), which initializes libthr, which needs memory.
//  - It may give direct memory, which a child of fork() shares with its parent. Both
//    would then change the same threads and locks.

struct pthread;

extern struct pthread *_thr_initial;

void *__crt_malloc(size_t);
void *__thr_malloc(size_t);
void __thr_malloc_init(void);

void *__sce_tls_malloc(size_t);
char *__thr_strdup(const char *);


// For tls.c, which runs before there is a thread that can lock anything.
void*
__sce_tls_malloc(size_t size) {
  if(_thr_initial) {
    return __thr_malloc(size);
  }
  __thr_malloc_init();

  return __crt_malloc(size);
}


char*
__thr_strdup(const char *str) {
  size_t size = strlen(str) + 1;
  char *copy = __thr_malloc(size);

  return copy ? memcpy(copy, str, size) : 0;
}
