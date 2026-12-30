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
#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>

#include "heap.h"


#define WEAK __attribute__((weak)) // programs may have their own


void *__sce_je_malloc(size_t size);
void *__sce_je_calloc(size_t num, size_t size);
void *__sce_je_realloc(void *ptr, size_t size);
void __sce_je_free(void *ptr);
int __sce_je_posix_memalign(void **ptr, size_t alignment, size_t size);
void *__sce_je_aligned_alloc(size_t alignment, size_t size);
size_t __sce_je_malloc_usable_size(const void *ptr);

// Of jemalloc
void _malloc_prefork(void);
void _malloc_postfork(void);

// See libc/sce/malloc/malloc_pages.c
int __sce_malloc_prefork(void);
void __sce_malloc_postfork(void);

// A static program has no libraries, and may not have this one.
int sceKernelDlsym(int handle, const char *name, void **addr) WEAK;


// Each library has a libc of its own. They all use the heap of the main program, so
// that one can free what another has allocated, and fork() knows all of the memory.
// sce-lld makes the main program export this. Change the name when the struct changes,
// since libraries and programs may be built with different versions of the SDK.
#define HEAP_NAME "__sce_heap_v1"

const heap_t __sce_heap_v1 = {
  .malloc = __sce_je_malloc,
  .calloc = __sce_je_calloc,
  .realloc = __sce_je_realloc,
  .free = __sce_je_free,
  .posix_memalign = __sce_je_posix_memalign,
  .aligned_alloc = __sce_je_aligned_alloc,
  .malloc_usable_size = __sce_je_malloc_usable_size,
  .prefork = _malloc_prefork,
  .postfork = _malloc_postfork,
  .prefork_pages = __sce_malloc_prefork,
  .postfork_pages = __sce_malloc_postfork,
};


// The main program is loaded before anything calls malloc(), so threads that get here
// at the same time all find the same heap.
const heap_t*
__sce_heap(void) {
  static const heap_t *_Atomic heap;
  const heap_t *res = atomic_load_explicit(&heap, memory_order_relaxed);
  void *addr = 0;

  if(res) {
    return res;
  }

  // 0 is the main program. It may lack a heap for us, e.g. if it is one of Sony's.
  if(sceKernelDlsym && !sceKernelDlsym(0, HEAP_NAME, &addr) && addr) {
    res = addr;
  } else {
    res = &__sce_heap_v1;
  }
  atomic_store_explicit(&heap, res, memory_order_relaxed);

  return res;
}


// clang takes for granted that memory from operator new is aligned to 32 bytes on
// the PS4 and PS5 (__STDCPP_DEFAULT_NEW_ALIGNMENT__), where jemalloc, which these
// functions are in front of, only aligns to 16. What it gives for a multiple of
// 32 bytes is aligned to 32.
static size_t
round_size(size_t size) {
  if(size <= 16 || size > PTRDIFF_MAX) {
    return size;
  }

  return (size + 31) & ~(size_t)31;
}


WEAK void*
malloc(size_t size) {
  return __sce_heap()->malloc(round_size(size));
}


WEAK void*
calloc(size_t num, size_t size) {
  size_t total;

  if(__builtin_mul_overflow(num, size, &total)) {
    errno = ENOMEM;
    return 0;
  }

  return __sce_heap()->calloc(1, round_size(total));
}


WEAK void*
realloc(void *ptr, size_t size) {
  return __sce_heap()->realloc(ptr, round_size(size));
}


WEAK void
free(void *ptr) {
  __sce_heap()->free(ptr);
}


WEAK int
posix_memalign(void **ptr, size_t alignment, size_t size) {
  return __sce_heap()->posix_memalign(ptr, alignment, size);
}


WEAK void*
aligned_alloc(size_t alignment, size_t size) {
  return __sce_heap()->aligned_alloc(alignment, size);
}


WEAK size_t
malloc_usable_size(const void *ptr) {
  return __sce_heap()->malloc_usable_size(ptr);
}
