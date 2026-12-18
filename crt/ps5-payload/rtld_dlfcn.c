/* Copyright (C) 2025 John Törnblom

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

#include "kernel.h"
#include "rtld.h"
#include "rtld_dlfcn.h"


/**
 * Macros of dlfcn.h.
 **/
#define RTLD_NEXT    ((void*)-1)
#define RTLD_DEFAULT ((void*)-2)
#define RTLD_SELF    ((void*)-3)

#define RTLD_LAZY     0x0001
#define RTLD_NOW      0x0002
#define RTLD_MODEMASK 0x0003
#define RTLD_GLOBAL   0x0100
#define RTLD_LOCAL    0x0000
#define RTLD_TRACE    0x0200
#define RTLD_NODELETE 0x1000
#define RTLD_NOLOAD   0x2000


/**
 * Dependencies to standard libraries.
 **/
static int (*snprintf)(char*, unsigned long, const char*, ...) = 0;
static void* (*calloc)(unsigned long, unsigned long) = 0;
static void (*free)(void*) = 0;
static char** (*getargv)(void) = 0;
static int (*getargc)(void) = 0;
static char*** environ = 0;


/**
 * Global variables.
 **/
static char g_error[1280];
static int g_error_pending = 0;
static rtld_lib_t* g_root = 0;


/**
 * Remember an error for dlerror().
 **/
static void
seterror(const char* subject, const char* reason) {
  snprintf(g_error, sizeof g_error, "%s: %s", subject, reason);
  g_error_pending = 1;
}


// These are weak, so that payloads can have their own.
__attribute__((weak)) void*
dlopen(const char *filename, int flags) {
  rtld_lib_t* lib;

  if(!(flags & RTLD_MODEMASK)) {
    seterror("dlopen", "Invalid flags");
    return 0;
  }
  if(flags & RTLD_TRACE) {
    seterror("dlopen", "Unsupported flags");
    return 0;
  }
  if(flags & RTLD_NOLOAD) {
    seterror("dlopen", "Unsupported flags");
    return 0;
  }

  if(!filename) {
    return g_root;
  }

  if(!(lib=__rtld_lib_new(g_root, filename))) {
    seterror(filename, "Out of memory");
    return 0;
  }

  if(__rtld_lib_open(lib)) {
    seterror(filename, "Unable to load the library");
    __rtld_lib_destroy(lib);
    return 0;
  }

  if(flags & RTLD_GLOBAL) {
    __rtld_lib_append_dep(g_root, lib);
  }

  __rtld_lib_init(lib, getargc(), getargv(), *environ);

  return lib;
}


__attribute__((weak)) int
dladdr(void *addr, Dl_info *info) {
  rtld_lib_t* lib = __rtld_lib_addr2lib(g_root, addr);

  if(lib) {
    info->dli_fname = lib->soname;
    info->dli_fbase = lib->mapbase;
    info->dli_sname = __rtld_lib_addr2sym(lib, addr);
    info->dli_saddr = __rtld_lib_sym2addr(lib, info->dli_sname);
    return 1;
  }

  seterror("dladdr", "No library contains the address");

  return 0;
}


__attribute__((weak)) void*
dlsym(void *handle, const char *symbol) {
  rtld_lib_t* lib = handle;
  void* addr = 0;

  if(handle == 0) {
    seterror(symbol, "Unsupported handle");
    return 0;
  }
  if(handle == RTLD_NEXT) {
    seterror(symbol, "Unsupported handle");
    return 0;
  }
  if(handle == RTLD_SELF) {
    seterror(symbol, "Unsupported handle");
    return 0;
  }
  if(handle == RTLD_DEFAULT) {
    lib = g_root;
  }

  if((lib=__rtld_lib_sym2lib(lib, symbol))) {
    if((addr=__rtld_lib_sym2addr(lib, symbol))) {
      return addr;
    }
  }

  seterror(symbol, "Undefined symbol");
  return 0;
}


__attribute__((weak)) int
dlclose(void *handle) {
  rtld_lib_t* lib = handle;

  // from dlopen(NULL)
  if(g_root == lib) {
    return 0;
  }

  if(!lib) {
    seterror("dlclose", "Invalid handle");
    return -1;
  }

  __rtld_lib_fini(lib);

  if(__rtld_lib_close(lib)) {
    seterror(lib->soname, "Unable to unload the library");
    return -1;
  }
  if(lib->refcnt <= 0) {
    __rtld_lib_destroy(lib);
  }

  return 0;
}


__attribute__((weak)) char*
dlerror(void) {
  if(!g_error_pending) {
    return 0;
  }

  g_error_pending = 0;
  return g_error;
}


void __rtld_dlfcn_setroot(rtld_lib_t *lib) {
  g_root = lib;
}


int
__rtld_dlfcn_init(void) {
  if(!KERNEL_DLSYM(0x2, calloc)) {
    return -1;
  }
  if(!KERNEL_DLSYM(0x2, free)) {
    return -1;
  }
  if(!KERNEL_DLSYM(0x2, snprintf)) {
    return -1;
  }

  if(!KERNEL_DLSYM(0x1, getargc)) {
    if(!KERNEL_DLSYM(0x2001, getargc)) {
      return -1;
    }
  }
  if(!KERNEL_DLSYM(0x1, getargv)) {
    if(!KERNEL_DLSYM(0x2001, getargv)) {
      return -1;
    }
  }
  if(!KERNEL_DLSYM(0x1, environ)) {
    if(!KERNEL_DLSYM(0x2001, environ)) {
      return -1;
    }
  }

  return 0;
}

