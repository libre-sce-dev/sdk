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

#include <sys/param.h>
#include <sys/mman.h>
#include <sys/sysctl.h>
#include <sys/user.h>

#include "../malloc/heap.h"


#define SYS_budget_set 571

pid_t __sys_fork(void);

// Of libthr, which only static programs have. It calls _Fork().
pid_t __thr_fork(void) __attribute__((weak));


// The PS5 crashes when a child process unmaps direct memory of its parent, which it
// also does when it exits. So keep the child from getting any; if it uses that
// memory, only the child crashes. sceKernelVirtualQuery() does not show all of it.
//
// The same goes for a read-only page that libSceSystemService shares with processes of
// the system. The kernel does not tell what is shared, but memory of the program itself
// has no more than two references.
//
// The PS4 crashes when a file is unmapped that was mapped during fork(), once the child
// has ended. The parent also unmaps it when it exits. So keep mapped files from the
// child; if it uses them, only the child crashes.
static int
keep_memory(void) {
  int mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_VMMAP, getpid()};
  struct kinfo_vmentry *kve;
  size_t size, len;
  char *buf, *pos;
  int error;

  if(sysctl(mib, nitems(mib), NULL, &size, NULL, 0)) {
    return -1;
  }

  // malloc() is locked here. Other threads may map more meanwhile, so leave room.
  size = len = size * 2;
  buf = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);
  if(buf == MAP_FAILED) {
    return -1;
  }

  error = sysctl(mib, nitems(mib), buf, &len, NULL, 0);
  for(pos=buf; !error && pos<buf+len; pos+=kve->kve_structsize) {
    kve = (struct kinfo_vmentry*)pos;
    if(kve->kve_structsize <= 0) {
      break;
    }
#ifdef __ORBIS__
    if(kve->kve_type == KVME_TYPE_VNODE) {
#else
    if(kve->kve_type == KVME_TYPE_DEVICE ||
       (kve->kve_type == KVME_TYPE_DEFAULT && kve->kve_protection == KVME_PROT_READ &&
        kve->kve_ref_count > 2)) {
#endif
      error = minherit((void*)kve->kve_start, kve->kve_end - kve->kve_start,
                       INHERIT_NONE);
    }
  }
  munmap(buf, size);

  return error;
}


// A child process must reset its budget before it can do much else.
//
// In dynamic programs, libkernel of the child still has the thread ID of the parent,
// so pthread_kill() of itself does nothing; use raise(). Do not update the ID here:
// the child could then not unlock mutexes that were locked before fork().
//
// Note that on the PS5, signal handlers do not work in every child process. Some
// crash when the first handler is called, as the kernel jumps to a wrong address.
pid_t
_Fork(void) {
  pid_t pid;

  if(__sce_heap()->prefork_pages()) {
    return -1;
  }
  if(keep_memory()) {
    __sce_heap()->postfork_pages();
    return -1;
  }
  if(!(pid=__sys_fork())) {
    syscall(SYS_budget_set, 0);
  }
  __sce_heap()->postfork_pages();

  return pid;
}


pid_t
fork(void) {
  pid_t pid;
  int err;

  if(__thr_fork) {
    return __thr_fork();
  }

  // libthr does this on FreeBSD
  __sce_heap()->prefork();
  pid = _Fork();
  err = errno;
  __sce_heap()->postfork();
  errno = err;

  return pid;
}


// The child of a real vfork() would return from here on the stack of its parent.
pid_t
vfork(void) {
  return fork();
}
