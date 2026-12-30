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

// Included before jemalloc.c, see the makefile. Renames the functions that
// sce/malloc/malloc.c has in front of them.

#include <sys/cdefs.h>

#define malloc  __sce_je_malloc
#define calloc  __sce_je_calloc
#define realloc __sce_je_realloc
#define free    __sce_je_free
#define posix_memalign     __sce_je_posix_memalign
#define aligned_alloc      __sce_je_aligned_alloc
#define malloc_usable_size __sce_je_malloc_usable_size

// Let it see the names above.
#undef  __weak_reference
#define __weak_reference(sym, alias)     __sce_weak_reference(sym, alias)
#define __sce_weak_reference(sym, alias) \
  __asm__(".weak " #alias);              \
  __asm__(".equ " #alias ", " #sym)
