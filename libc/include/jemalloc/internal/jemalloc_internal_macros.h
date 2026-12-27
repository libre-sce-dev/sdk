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

// Changes the configuration of jemalloc for the consoles. This header comes right
// after the ones with FreeBSD's configuration.

#include_next <jemalloc/internal/jemalloc_internal_macros.h>

// libkernel does not call _malloc_thread_cleanup() when a thread exits.
#undef JEMALLOC_MALLOC_THREAD_CLEANUP

// libkernel does not use this malloc(), so any thread may be the first to.
#define JEMALLOC_THREADED_INIT

// Also used in libraries that are loaded later.
#undef  JEMALLOC_TLS_MODEL
#define JEMALLOC_TLS_MODEL

// 16 KiB instead of 4 KiB
#undef  LG_PAGE
#define LG_PAGE 14
