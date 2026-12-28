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
#include <stdint.h>
#include <stdlib.h>


void *__sce_je_malloc(size_t size);
void *__sce_je_calloc(size_t num, size_t size);
void *__sce_je_realloc(void *ptr, size_t size);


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


void*
malloc(size_t size) {
  return __sce_je_malloc(round_size(size));
}


void*
calloc(size_t num, size_t size) {
  size_t total;

  if(__builtin_mul_overflow(num, size, &total)) {
    errno = ENOMEM;
    return 0;
  }

  return __sce_je_calloc(1, round_size(total));
}


void*
realloc(void *ptr, size_t size) {
  return __sce_je_realloc(ptr, round_size(size));
}
