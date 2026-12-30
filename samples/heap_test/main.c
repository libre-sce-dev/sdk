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

// Checks that a library uses the heap of the main program: each frees and resizes
// what the other has allocated, also from several threads.

#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "print.h"

#define NB_THREADS 4
#define NB_ROUNDS  20000

const void *__sce_heap(void) __attribute__((weak));

const void *lib_heap(void);
void *lib_malloc(size_t size);
void *lib_realloc(void *ptr, size_t size);
void lib_free(void *ptr);

int sceKernelIsInSandbox(void);
int sceSystemServiceLoadExec(const char *path, char *const argv[]);


// Sizes up to 4 MiB, so that all kinds of allocations are used
static size_t
random_size(unsigned int *seed) {
  return 1 + rand_r(seed) % ((size_t)1 << (4 + rand_r(seed) % 19));
}


static void*
test_thread(void *arg) {
  unsigned int seed = (uintptr_t)arg;

  for(int i=0; i<NB_ROUNDS; i++) {
    size_t size = random_size(&seed);
    uint8_t *ptr = lib_malloc(size);

    if(!ptr || ptr[0] != 0x5a || ptr[size-1] != 0x5a) {
      return (void*)"lib_malloc";
    }
    if(!(ptr=realloc(ptr, size + 100)) || ptr[size-1] != 0x5a) {
      return (void*)"realloc";
    }
    if(!(ptr=lib_realloc(ptr, size)) || ptr[size-1] != 0x5a) {
      return (void*)"lib_realloc";
    }
    if(i % 2) {
      free(ptr);
    } else {
      lib_free(ptr);
    }
  }

  return 0;
}


static int
test(void) {
  pthread_t threads[NB_THREADS];
  int failed = 0;

  if(!__sce_heap) {
    print("[heap_test] built with an SDK without a shared heap\n");
    return -1;
  }
  print("[heap_test] heap of the program %p, of the library %p\n", __sce_heap(),
        lib_heap());
  if(__sce_heap() != lib_heap()) {
    // Mixing them would crash
    print("[heap_test] not shared\n");
    return -1;
  }

  for(uintptr_t i=0; i<NB_THREADS; i++) {
    if(pthread_create(&threads[i], 0, test_thread, (void*)(i + 1))) {
      print("[heap_test] pthread_create failed\n");
      return -1;
    }
  }
  for(int i=0; i<NB_THREADS; i++) {
    void *error = 0;

    pthread_join(threads[i], &error);
    if(error) {
      print("[heap_test] thread %d: %s failed\n", i, (char*)error);
      failed = 1;
    }
  }

  return failed ? -1 : 0;
}


int
main(void) {
  int err;

  print("[heap_test] start\n");
  err = test();
  print("[heap_test] %s\n", err ? "FAILED" : "all ok");

  // An installed app that calls exit() is killed with SIGSYS on the PS4
  if(sceKernelIsInSandbox()) {
    sceSystemServiceLoadExec("exit", NULL);
  }

  return err ? 1 : 0;
}
