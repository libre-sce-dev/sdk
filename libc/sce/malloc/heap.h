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

#pragma once

#include <stddef.h>


// See malloc.c
typedef struct heap {
  void *(*malloc)(size_t size);
  void *(*calloc)(size_t num, size_t size);
  void *(*realloc)(void *ptr, size_t size);
  void (*free)(void *ptr);
  int (*posix_memalign)(void **ptr, size_t alignment, size_t size);
  void *(*aligned_alloc)(size_t alignment, size_t size);
  size_t (*malloc_usable_size)(const void *ptr);
  void (*prefork)(void);
  void (*postfork)(void);
  int (*prefork_pages)(void);
  void (*postfork_pages)(void);
} heap_t;


// The heap that this module uses
const heap_t *__sce_heap(void);
