/* Copyright (C) 2026 John Törnblom

This program is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 3, or (at your option) any
later version.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; see the file COPYING. If not, see
<http://www.gnu.org/licenses/>.  */

#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

uint64_t* libtls_data(void);
char* libtls_bss(void);
uint64_t libtls_module_id(void);

#define SYS_dynlib_get_list    592
#define SYS_dynlib_get_info_ex 608

int syscall(int number, ...);

typedef struct dynlib_info_ex {
  uint64_t size;
  char name[256];
  int32_t handle;
  uint32_t tls_index;
  uint64_t tls_init_addr;
  uint32_t tls_init_size;
  uint32_t tls_size;
  uint32_t tls_offset;
  uint32_t tls_align;
  uint64_t init_proc_addr;
  uint64_t fini_proc_addr;
  uint64_t reserved1;
  uint64_t reserved2;
  uint64_t eh_frame_hdr_addr;
  uint64_t eh_frame_addr;
  uint32_t eh_frame_hdr_size;
  uint32_t eh_frame_size;
  struct {
    uint64_t addr;
    uint32_t size;
    uint32_t prot;
  } segments[4];
  uint32_t segment_count;
  uint32_t ref_count;
} dynlib_info_ex_t;

/* Every loaded module with thread-locals, as the kernel describes them. */
static void
list_tls_modules(void) {
  int handles[256];
  size_t count = 0;

  if(syscall(SYS_dynlib_get_list, handles, 256, &count) < 0) {
    printf("dynlib_get_list failed\n");
    return;
  }
  for(size_t i=0; i<count && i<256; i++) {
    dynlib_info_ex_t mod;
    memset(&mod, 0, sizeof(mod));
    mod.size = sizeof(mod);
    if(syscall(SYS_dynlib_get_info_ex, handles[i], 0, &mod) < 0) {
      continue;
    }
    if(mod.tls_size || mod.tls_init_size || !strcmp(mod.name, "libtls.so") ||
       strstr(mod.name, "libtls")) {
      printf("  module %-28s handle %#x tls_index %u size %#x init %#x offset %#x align %u\n",
	     mod.name, mod.handle, mod.tls_index, mod.tls_size, mod.tls_init_size,
	     mod.tls_offset, mod.tls_align);
    }
  }
}

static __thread uint64_t exe_tls = 0xaabbccddeeff0011ull;

struct report {
  uintptr_t exe, data, bss;
  uint64_t data_value;
  int bss_zero;
};

static void
look(struct report* r) {
  r->exe = (uintptr_t)&exe_tls;
  r->data = (uintptr_t)libtls_data();
  r->bss = (uintptr_t)libtls_bss();
  r->data_value = *libtls_data();
  r->bss_zero = 1;
  for(int i=0; i<256; i++) {
    if(libtls_bss()[i]) {
      r->bss_zero = 0;
    }
  }
}

static void*
thread_main(void* arg) {
  look(arg);
  // Write ours; the main thread's must not change.
  *libtls_data() = 0xdead;
  memset(libtls_bss(), 0x5a, 256);
  return 0;
}

static int
overlaps(uintptr_t a, size_t asz, uintptr_t b, size_t bsz) {
  return a < b + bsz && b < a + asz;
}

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
  struct report m, t;
  pthread_t thread;
  int ok = 1;

  int fd = open("/dev/console", O_WRONLY);
  dup2(fd, 1);
  dup2(fd, 2);

  look(&m);
  pthread_create(&thread, 0, thread_main, &t);
  pthread_join(thread, 0);

  printf("modules with thread-locals:\n");
  list_tls_modules();
  printf("libtls.so's tls_index holds module id %lu\n", libtls_module_id());
  printf("main thread:   exe_tls %#lx, lib data %#lx = %#lx, lib bss %#lx (%s)\n",
	 m.exe, m.data, m.data_value, m.bss, m.bss_zero ? "zeroed" : "NOT ZEROED");
  printf("second thread: exe_tls %#lx, lib data %#lx = %#lx, lib bss %#lx (%s)\n",
	 t.exe, t.data, t.data_value, t.bss, t.bss_zero ? "zeroed" : "NOT ZEROED");

  if(m.data_value != 0x1122334455667788ull || t.data_value != 0x1122334455667788ull) {
    printf("FAIL: the library's initialized thread-local has the wrong value\n");
    ok = 0;
  }
  if(!m.bss_zero || !t.bss_zero) {
    printf("FAIL: the library's zeroed thread-local is not zeroed\n");
    ok = 0;
  }
  if(m.data == t.data || m.bss == t.bss) {
    printf("FAIL: both threads see the library's thread-locals at one address\n");
    ok = 0;
  }
  if(overlaps(m.data, 8, m.exe, 8) || overlaps(m.bss, 256, m.exe, 8)) {
    printf("FAIL: the library's thread-locals overlap the program's\n");
    ok = 0;
  }
  if(*libtls_data() != 0x1122334455667788ull || libtls_bss()[0]) {
    printf("FAIL: the second thread's writes changed the main thread's values\n");
    ok = 0;
  }
  if(exe_tls != 0xaabbccddeeff0011ull) {
    printf("FAIL: the program's thread-local was changed\n");
    ok = 0;
  }

  printf("%s\n", ok ? "PASS: thread-locals in a shared library work" : "thread-locals in a shared library are BROKEN");
  return !ok;
}
