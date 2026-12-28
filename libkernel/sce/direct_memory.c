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
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>

#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/sysctl.h>

// Sony's functions for memory that libc uses, see libc/sce/malloc/malloc_pages.c.
//
// Direct memory comes from a device. It stays allocated and mapped when that is
// closed, so there is no need to keep it open.

#define PAGE_SIZE 0x4000
#define MIB       ((size_t)1 << 20)

#define DMEM_ALLOCATE _IOWR(0x80, 1, struct dmem_allocate)
#define DMEM_RELEASE  _IOW(0x80, 2, struct dmem_release)
#define DMEM_GET_SIZE _IOR(0x80, 10, int64_t)


struct dmem_allocate {
  int64_t start; // Also the offset of what was allocated
  int64_t end;
  size_t size;
  size_t alignment;
  int type;
};

struct dmem_release {
  int64_t offset;
  size_t size;
};


int __sys_close(int);
int __sys_dmem_container(int);
int __sys_open(const char *, int, ...);


// Sony's functions return errors this way, and not in errno.
static int
sce_error(int error) {
  return 0x80020000 | error;
}


static int
dmem_open(void) {
  char path[] = "/dev/dmem0";
  int container = __sys_dmem_container(-1); // -1 only asks which one is in use

  if(container < 0) {
    return -1;
  }
  path[sizeof(path) - 2] += container;

  return __sys_open(path, O_RDWR | O_CLOEXEC);
}


static int
dmem_ioctl(unsigned long request, void *arg) {
  int res = 0;
  int fd;

  if((fd=dmem_open()) < 0) {
    return sce_error(errno);
  }
  if(ioctl(fd, request, arg)) {
    res = sce_error(errno);
  }
  __sys_close(fd);

  return res;
}


int
sceKernelAvailableFlexibleMemorySize(size_t *size) {
  size_t available = 0;
  size_t len = sizeof(available);

  if(sysctlbyname("vm.budgets.mlock_avail", &available, &len, 0, 0)) {
    return sce_error(errno);
  }

  // Sony's function keeps 1 MiB for itself, and rounds down.
  *size = available > MIB ? (available - MIB) & ~(MIB - 1) : 0;

  return 0;
}


int64_t
sceKernelGetDirectMemorySize(void) {
  int64_t size = 0;

  return dmem_ioctl(DMEM_GET_SIZE, &size) ? 0 : size;
}


int
sceKernelAllocateDirectMemory(int64_t start, int64_t end, size_t size,
                              size_t alignment, int type, int64_t *offset) {
  struct dmem_allocate arg = {start, end, size, alignment, type};
  int res = dmem_ioctl(DMEM_ALLOCATE, &arg);

  if(!res) {
    *offset = arg.start;
  }

  return res;
}


int
sceKernelMapDirectMemory(void **addr, size_t size, int prot, int flags,
                         int64_t offset, size_t alignment) {
  void *res;
  int fd;

  if(alignment < PAGE_SIZE) {
    alignment = PAGE_SIZE;
  }
  if(alignment & (alignment - 1) || alignment >> 31) {
    return sce_error(EINVAL);
  }

  if((fd=dmem_open()) < 0) {
    return sce_error(errno);
  }
  flags |= MAP_SHARED | MAP_ALIGNED(__builtin_ctzl(alignment));
  if((res=mmap(*addr, size, prot, flags, fd, offset)) == MAP_FAILED) {
    int error = errno;
    __sys_close(fd);
    return sce_error(error);
  }
  __sys_close(fd);
  *addr = res;

  return 0;
}


int
sceKernelReleaseDirectMemory(int64_t offset, size_t size) {
  struct dmem_release arg = {offset, size};

  return dmem_ioctl(DMEM_RELEASE, &arg);
}
