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
#include <unistd.h>


#define SYS_budget_set 571

pid_t __sys_fork(void);

// Of jemalloc; libthr calls these on FreeBSD.
void _malloc_prefork(void);
void _malloc_postfork(void);

// See libc/sce/malloc/malloc_pages.c
int __sce_malloc_prefork(void);
void __sce_malloc_postfork(void);

// Of libthr, which only static programs have. It calls _Fork().
pid_t __thr_fork(void) __attribute__((weak));


// A child process must reset its budget before it can do much else.
pid_t
_Fork(void) {
  pid_t pid;

  if(__sce_malloc_prefork()) {
    return -1;
  }
  if(!(pid=__sys_fork())) {
    syscall(SYS_budget_set, 0);
  }
  __sce_malloc_postfork();

  return pid;
}


pid_t
fork(void) {
  pid_t pid;
  int err;

  if(__thr_fork) {
    return __thr_fork();
  }

  _malloc_prefork();
  pid = _Fork();
  err = errno;
  _malloc_postfork();
  errno = err;

  return pid;
}


// The child of a real vfork() would return from here on the stack of its parent.
pid_t
vfork(void) {
  return fork();
}
