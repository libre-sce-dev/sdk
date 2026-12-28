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
#include <sys/mman.h>

struct pthread;

extern struct pthread *_thr_initial;

void *__je_bootstrap_malloc(size_t);
void *__sce_early_malloc(size_t);


// Memory for the first thread, which is never freed. The malloc() of libc calls
// pthread_self(), which initializes libthr, so that must not call malloc().
//
// tls.c uses this too, also for other threads, whose memory it frees.
void*
__sce_early_malloc(size_t size) {
  void *ptr;

  if(_thr_initial) {
    return __je_bootstrap_malloc(size);
  }

  ptr = mmap(0, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);

  return ptr == MAP_FAILED ? 0 : ptr;
}
