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

#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


#define MAX_SYMBOL_SIZE 320


size_t
backtrace(void **buffer, size_t size) {
  void **frame = __builtin_frame_address(0);
  void *addr = __builtin_return_address(0);
  void **next;
  size_t i;

  for(i=0; i<size && addr; i++) {
    buffer[i] = addr;
    next = (void**)*frame;
    if(next <= frame || ((uintptr_t)next & (sizeof(void*) - 1))) {
      i++;
      break;
    }
    frame = next;
    addr = *(frame+1);
  }

  return i;
}


static int
format_symbol(char *buf, size_t size, const void *addr) {
  Dl_info dli;

  if(!dladdr(addr, &dli)) {
    return snprintf(buf, size, "? [0x%p]", addr);
  }

  return snprintf(buf, size, "%s(%s+0x%p) [0x%p]", dli.dli_fname,
                  dli.dli_sname ? dli.dli_sname : "",
                  (void*)(addr - dli.dli_fbase), addr);
}


char**
backtrace_symbols(void *const *buffer, size_t size) {
  char **symbols = malloc(size * (sizeof(char*) + MAX_SYMBOL_SIZE));
  char *str = (char*)(symbols + size);

  if(!symbols) {
    return 0;
  }

  for(size_t i=0; i<size; i++, str+=MAX_SYMBOL_SIZE) {
    format_symbol(str, MAX_SYMBOL_SIZE, buffer[i]);
    symbols[i] = str;
  }

  return symbols;
}


int
backtrace_symbols_fd(void *const* buffer, size_t size, int fd) {
  char sym[MAX_SYMBOL_SIZE];

  for(size_t i=0; i<size; i++) {
    format_symbol(sym, sizeof sym, buffer[i]);
    strlcat(sym, "\n", sizeof sym);
    if(write(fd, sym, strlen(sym)) != strlen(sym)) {
      return -1;
    }
  }

  return 0;
}
