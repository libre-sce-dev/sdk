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

// The library of the test, with a libc of its own.

#include <stdlib.h>
#include <string.h>

const void *__sce_heap(void) __attribute__((weak));


const void*
lib_heap(void) {
  return __sce_heap ? __sce_heap() : 0;
}


void*
lib_malloc(size_t size) {
  void *ptr = malloc(size);

  return ptr ? memset(ptr, 0x5a, size) : 0;
}


void*
lib_realloc(void *ptr, size_t size) {
  return realloc(ptr, size);
}


void
lib_free(void *ptr) {
  free(ptr);
}
