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

// Included before posix_spawn.c, see the makefile. FreeBSD runs the child in
// the memory of its parent, where it stores its error. There is no such thing
// on the consoles, so the child is a fork that sends its error through a pipe.

#include "namespace.h"

#include <errno.h>
#include <fcntl.h>
#include <sched.h>
#include <signal.h>
#include <spawn.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <sys/param.h>
#include <sys/queue.h>
#include <sys/wait.h>

// A fork has a stack already. This selects the code that does not allocate one.
#undef __amd64__

pid_t __sce_spawn(int (*fn)(void *), void *arg, volatile int *error);
void __sce_spawn_exit(int error) __dead2;

#define rfork(flags)  __sce_spawn(_posix_spawn_thr, &psa, &psa.error)
#define _exit(status) __sce_spawn_exit(psa->error)

// Used after an error, when the child may still be on its way out.
#undef  _waitpid
#define _waitpid(pid, status, options) waitpid(pid, status, 0)
