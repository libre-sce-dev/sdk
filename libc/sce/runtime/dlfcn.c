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

#include <dlfcn.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <link.h>
#include <sys/mman.h>
#include <sys/stat.h>


#define SYS_dynlib_dlsym       591
#define SYS_dynlib_get_list    592
#define SYS_dynlib_get_info_ex 608


const char* sceKernelGetFsSandboxRandomWord(void);
int sceKernelLoadStartModule(const char* path, size_t argc, const void* argv,
                             uint32_t flags, void* opt, int* res);
int sceKernelStopUnloadModule(int handle, size_t argc, const void* argv,
                              uint32_t flags, void* opt, int* res);


#include "sprx_path.h"


#define MAX_MODULES  512
#define MAX_SEGMENTS 4


typedef struct dynlib_segment {
  uint64_t addr;
  uint32_t size;
  uint32_t prot;
} dynlib_segment_t;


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
  dynlib_segment_t segments[MAX_SEGMENTS];
  uint32_t segment_count;
  uint32_t ref_count;
} dynlib_info_ex_t;


// From the linker script. A static program does not have the first one.
extern const char _DYNAMIC[] __attribute__((weak, visibility("hidden")));
extern const char __image_base[] __attribute__((visibility("hidden")));
// Only a static program has this one.
extern const char __image_end[] __attribute__((weak, visibility("hidden")));
extern const char __eh_frame_hdr_start[] __attribute__((visibility("hidden")));
extern const char __eh_frame_hdr_end[] __attribute__((visibility("hidden")));


static _Thread_local char g_error[512];
static _Thread_local int g_error_pending = 0;


static void
seterror_errno(const char* subject, int errnum) {
  char reason[128];

  if(!subject) {
    subject = "(null)";
  }

  if(strerror_r(errnum, reason, sizeof reason)) {
    snprintf(reason, sizeof reason, "Unknown error %d", errnum);
  }
  snprintf(g_error, sizeof g_error, "%s: %s", subject, reason);
  g_error_pending = 1;
}


static void
seterror(const char* message) {
  snprintf(g_error, sizeof g_error, "%s", message);
  g_error_pending = 1;
}


// The handles of all loaded modules; returns their number, or -1.
static int
module_list(int handles[MAX_MODULES]) {
  size_t count = 0;

  if(syscall(SYS_dynlib_get_list, handles, MAX_MODULES, &count) < 0) {
    return -1;
  }

  return count > MAX_MODULES ? MAX_MODULES : count;
}


void*
dlopen(const char* path, int flags) {
  char resolved[PATH_MAX];
  int handle;

  if(!path) {
    return RTLD_DEFAULT;
  }

  if(sprx_path(path, resolved, sizeof(resolved))) {
    seterror_errno(path, ENOENT);
    return 0;
  }

  if((handle=sceKernelLoadStartModule(resolved, 0, 0, 0, 0, 0)) < 0) {
    seterror_errno(path, handle & 0xffff);
    return 0;
  }

  return (void*)(intptr_t)handle;
}


int
dlclose(void* handle) {
  int err;

  if(handle == RTLD_DEFAULT) {
    return 0;
  }

  if((err=sceKernelStopUnloadModule((int)(intptr_t)handle, 0, 0, 0, 0, 0)) < 0) {
    seterror_errno("dlclose", err & 0xffff);
    return -1;
  }

  return 0;
}


void*
dlsym(void* handle, const char* symbol) {
  int handles[MAX_MODULES];
  void* addr = 0;
  int count;

  // the kernel does not know RTLD_DEFAULT
  if(handle == RTLD_DEFAULT) {
    count = module_list(handles);
    for(int i=0; i<count; i++) {
      if(!syscall(SYS_dynlib_dlsym, handles[i], symbol, &addr)) {
        return addr;
      }
    }
    errno = count < 0 ? errno : ESRCH;
  }

  if(handle == RTLD_DEFAULT || syscall(SYS_dynlib_dlsym, handle, symbol, &addr) < 0) {
    if(errno == ESRCH) {
      snprintf(g_error, sizeof g_error, "%s: Undefined symbol", symbol);
      g_error_pending = 1;
    } else {
      seterror_errno(symbol, errno);
    }
    return 0;
  }

  return addr;
}


char*
dlerror(void) {
  if(!g_error_pending) {
    return 0;
  }

  g_error_pending = 0;
  return g_error;
}


// Returns the address of the module's first segment, or 0.
static uintptr_t
module_info(int handle, dynlib_info_ex_t *mod) {
  uintptr_t base = UINTPTR_MAX;

  memset(mod, 0, sizeof *mod);
  mod->size = sizeof *mod;

  if(syscall(SYS_dynlib_get_info_ex, handle, 0, mod) < 0) {
    return 0;
  }

  mod->name[sizeof mod->name - 1] = 0;
  if(mod->segment_count > MAX_SEGMENTS) {
    mod->segment_count = MAX_SEGMENTS;
  }

  for(uint32_t i=0; i<mod->segment_count; i++) {
    if(mod->segments[i].size && mod->segments[i].addr < base) {
      base = mod->segments[i].addr;
    }
  }

  return base == UINTPTR_MAX ? 0 : base;
}


int
dladdr(const void* paddr, Dl_info* info) {
  static _Thread_local char fname[256];
  uintptr_t addr = (uintptr_t)paddr;
  int handles[MAX_MODULES];
  dynlib_info_ex_t mod;
  uintptr_t base;
  int count;

  // the kernel does not list a static program
  if(!_DYNAMIC && addr >= (uintptr_t)__image_base &&
     addr < (uintptr_t)__image_end) {
    info->dli_fname = getprogname();
    info->dli_fbase = (void*)__image_base;
    info->dli_sname = 0;
    info->dli_saddr = 0;
    return 1;
  }

  if((count=module_list(handles)) < 0) {
    seterror_errno("dladdr", errno);
    return 0;
  }

  for(int i=0; i<count; i++) {
    if(!(base=module_info(handles[i], &mod))) {
      continue;
    }

    for(uint32_t j=0; j<mod.segment_count; j++) {
      if(addr >= mod.segments[j].addr &&
         addr - mod.segments[j].addr < mod.segments[j].size) {
        strcpy(fname, mod.name);
        info->dli_fname = fname;
        info->dli_fbase = (void*)base;
        info->dli_sname = 0;
        info->dli_saddr = 0;
        return 1;
      }
    }
  }

  seterror("dladdr: No loaded module contains the address");
  return 0;
}


// The kernel does not list a static program, whose headers are not in memory either.
// The unwinder only needs to know where the code is, and the table for it.
static int
static_iterate_phdr(int (*callback)(struct dl_phdr_info*, size_t, void*),
                    void* data) {
  Elf_Phdr phdr[2] = {
    {
      .p_type = PT_LOAD,
      .p_flags = PF_R | PF_X,
      .p_vaddr = (uintptr_t)__image_base,
      .p_memsz = __eh_frame_hdr_start - __image_base,
    }, {
      .p_type = PT_GNU_EH_FRAME,
      .p_flags = PF_R,
      .p_vaddr = (uintptr_t)__eh_frame_hdr_start,
      .p_memsz = __eh_frame_hdr_end - __eh_frame_hdr_start,
    }
  };
  struct dl_phdr_info info = {
    .dlpi_name = getprogname(),
    .dlpi_phdr = phdr,
    .dlpi_phnum = 2,
  };

  return callback(&info, sizeof(info), data);
}


int
dl_iterate_phdr(int (*callback)(struct dl_phdr_info*, size_t, void*),
                void* data) {
  Elf_Phdr phdr[MAX_SEGMENTS + 1];
  int handles[MAX_MODULES];
  struct dl_phdr_info info;
  dynlib_info_ex_t mod;
  uintptr_t base;
  Elf_Phdr *ph;
  int count;
  int ret;

  if(!_DYNAMIC) {
    return static_iterate_phdr(callback, data);
  }

  count = module_list(handles);

  for(int i=0; i<count; i++) {
    if(!(base=module_info(handles[i], &mod))) {
      continue;
    }

    memset(phdr, 0, sizeof(phdr));
    ph = phdr;
    for(uint32_t j=0; j<mod.segment_count; j++) {
      if(!mod.segments[j].size) {
        continue;
      }
      ph->p_type = PT_LOAD;
      ph->p_vaddr = mod.segments[j].addr - base;
      ph->p_memsz = mod.segments[j].size;
      ph->p_flags = ((mod.segments[j].prot & PROT_READ) ? PF_R : 0) |
                    ((mod.segments[j].prot & PROT_WRITE) ? PF_W : 0) |
                    ((mod.segments[j].prot & PROT_EXEC) ? PF_X : 0);
      ph++;
    }
    if(mod.eh_frame_hdr_addr && mod.eh_frame_hdr_size) {
      ph->p_type = PT_GNU_EH_FRAME;
      ph->p_vaddr = mod.eh_frame_hdr_addr - base;
      ph->p_memsz = mod.eh_frame_hdr_size;
      ph->p_flags = PF_R;
      ph++;
    }

    memset(&info, 0, sizeof(info));
    info.dlpi_addr = base;
    info.dlpi_name = mod.name;
    info.dlpi_phdr = phdr;
    info.dlpi_phnum = ph - phdr;

    if((ret=callback(&info, sizeof(info), data))) {
      return ret;
    }
  }

  return 0;
}
