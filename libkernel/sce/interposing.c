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

#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>

#include "libc_private.h"

#define SLOT(name) [INTERPOS_##name] = (interpos_func_t)__sys_##name


int __sys_nanosleep(const struct timespec *, struct timespec *);
int __sys_openat(int, const char *, int, ...);
int __sys_sigwait(const sigset_t *, int *);


// What FreeBSD's files in here look up. The table of libc is for the functions
// of libc itself, see libc/sce/runtime/interposing.c.
interpos_func_t __libkernel_interposing[INTERPOS_MAX] = {
  SLOT(nanosleep),
  SLOT(openat),
  SLOT(recvfrom),
  SLOT(sendto),
  SLOT(sigwait),
  SLOT(wait4),
};
