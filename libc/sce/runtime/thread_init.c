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

#include <pthread_np.h>

#include "libc_private.h"


// exit() refers to this one, so that a program always has the code below. On
// FreeBSD, it is part of libthr.
int _thread_autoinit_dummy_decl;


// libthr sets this once there are threads, but libkernel does not.
static void __attribute__((constructor(101)))
thread_init(void) {
  // not for static programs, which have no threads yet: see libkernel/sce/pthread.c
  __isthreaded = pthread_main_np() >= 0;
}
