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
#include <sched.h>
#include <stdatomic.h>
#include <stdint.h>
#include <string.h>

#include <sys/mman.h>


// An application has little flexible memory, 448 MiB on the PS4, which is all
// that mmap() gives. Most of the memory is direct memory, which the GPU uses too.
// jemalloc gets its memory here: flexible memory, until only KEEP_FREE is left
// for the stacks of threads, for libraries, and for others that use mmap(), and
// then direct memory. System processes, which payloads run in, may not have any
// direct memory.
//
// Note that a child of fork() shares direct memory with its parent, rather than
// getting a copy when either writes to it. The PS5 even crashes when such a child
// exits, so there is no fork() there while direct memory is in use here. That does
// not help programs that map direct memory by themselves; those must not fork().

#define KEEP_FREE  ((size_t)128 << 20)
#define CHUNK_SIZE ((size_t)2 << 20) // that of jemalloc

// One for each chunk of the 16 GiB that the PS5 has, so that there is always room
// when jemalloc gives back the middle of a block, which splits it in two.
#define MAX_BLOCKS 8192

// Memory that the CPU caches, for programs and the GPU
#ifdef __ORBIS__
#define MEMORY_TYPE 0
#else
#define MEMORY_TYPE 12
#endif


int sceKernelAvailableFlexibleMemorySize(size_t *size);
int64_t sceKernelGetDirectMemorySize(void);
int sceKernelAllocateDirectMemory(int64_t start, int64_t end, size_t size,
                                  size_t alignment, int type, int64_t *offset);
int sceKernelMapDirectMemory(void **addr, size_t size, int prot, int flags,
                             int64_t offset, size_t alignment);
int sceKernelReleaseDirectMemory(int64_t offset, size_t size);

void *__sce_malloc_mmap(void *addr, size_t size, int prot, int flags, int fd,
                        off_t offset);
int __sce_malloc_munmap(void *addr, size_t size);
int __sce_malloc_prefork(void);
void __sce_malloc_postfork(void);


// Direct memory in use
static struct {
  char *addr;
  size_t size;
  int64_t offset;
} blocks[MAX_BLOCKS];

static int nb_blocks;
static atomic_flag locked = ATOMIC_FLAG_INIT;


// Not a pthread mutex, which may need malloc() itself.
static void
lock(void) {
  while(atomic_flag_test_and_set_explicit(&locked, memory_order_acquire)) {
    sched_yield();
  }
}


static void
unlock(void) {
  atomic_flag_clear_explicit(&locked, memory_order_release);
}


static void*
map_direct(size_t size) {
  void *addr = 0;
  int64_t total = sceKernelGetDirectMemorySize();
  int64_t offset;

  // The PS5 may give direct memory to a process that has none. Do not take it.
  if(total <= 0 ||
     sceKernelAllocateDirectMemory(0, total, size, CHUNK_SIZE, MEMORY_TYPE,
                                   &offset)) {
    return MAP_FAILED;
  }

  lock();
  if(nb_blocks == MAX_BLOCKS ||
     sceKernelMapDirectMemory(&addr, size, PROT_READ | PROT_WRITE, 0, offset,
                              CHUNK_SIZE)) {
    unlock();
    sceKernelReleaseDirectMemory(offset, size);
    return MAP_FAILED;
  }
  blocks[nb_blocks].addr = addr;
  blocks[nb_blocks].size = size;
  blocks[nb_blocks].offset = offset;
  nb_blocks++;
  unlock();

  // jemalloc expects zeros, as from mmap()
  memset(addr, 0, size);

  return addr;
}


// Called by jemalloc instead of mmap().
void*
__sce_malloc_mmap(void *addr, size_t size, int prot, int flags, int fd,
                  off_t offset) {
  size_t available;
  void *res;

  // All memory is mapped for reading and writing right away, so there is nothing
  // to do before jemalloc uses it, and it cannot be given back this way.
  if(flags & MAP_FIXED) {
    return prot == PROT_NONE ? MAP_FAILED : addr;
  }
  prot = PROT_READ | PROT_WRITE;

  if(addr || size % CHUNK_SIZE) {
    return mmap(addr, size, prot, flags, fd, offset);
  }

  if(!sceKernelAvailableFlexibleMemorySize(&available) &&
     available < size + KEEP_FREE && (res=map_direct(size)) != MAP_FAILED) {
    return res;
  }
  if((res=mmap(addr, size, prot, flags, fd, offset)) == MAP_FAILED) {
    res = map_direct(size);
  }
  if(res == MAP_FAILED) {
    errno = ENOMEM;
  }

  return res;
}


// Called by jemalloc instead of munmap(), also with parts of what it got, or with
// several of those at once.
int
__sce_malloc_munmap(void *ptr, size_t size) {
  char *addr = ptr;
  char *end = addr + size;
  int res;

  // Locked, since another thread may get the same address right after munmap().
  lock();
  res = munmap(addr, size);
  for(int i=0; i<nb_blocks; i++) {
    char *block = blocks[i].addr;
    char *block_end = block + blocks[i].size;
    char *from = block > addr ? block : addr;
    char *to = block_end < end ? block_end : end;

    if(from >= to) {
      continue;
    }
    sceKernelReleaseDirectMemory(blocks[i].offset + (from - block), to - from);

    if(from == block && to == block_end) {
      blocks[i--] = blocks[--nb_blocks];
      continue;
    }
    if(from == block) {
      blocks[i].addr = to;
      blocks[i].size = block_end - to;
      blocks[i].offset += to - block;
      continue;
    }
    blocks[i].size = from - block;
    if(to < block_end && nb_blocks < MAX_BLOCKS) {
      blocks[nb_blocks].addr = to;
      blocks[nb_blocks].size = block_end - to;
      blocks[nb_blocks].offset = blocks[i].offset + (to - block);
      nb_blocks++;
    }
  }
  unlock();

  return res;
}


// Called by _Fork(). Without an error, the lock is held until the other one is
// called, by both the parent and its child.
int
__sce_malloc_prefork(void) {
  lock();
#ifdef __PROSPERO__
  if(nb_blocks) {
    unlock();
    errno = ENOMEM;
    return -1;
  }
#endif

  return 0;
}


void
__sce_malloc_postfork(void) {
  unlock();
}
