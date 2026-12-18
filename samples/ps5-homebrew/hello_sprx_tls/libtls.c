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

#include <stdint.h>

/* As Mesa's are: one initialized, one zeroed, both local to the library. */
static __thread uint64_t tls_data = 0x1122334455667788ull;
static __thread char tls_bss[256];

uint64_t*
libtls_data(void) {
  return &tls_data;
}

char*
libtls_bss(void) {
  return tls_bss;
}

// The module id that the loader put in the GOT for __tls_get_addr().
uint64_t
libtls_module_id(void) {
  const uint64_t* tls_index;
  __asm__("leaq tls_data@tlsld(%%rip), %0" : "=r"(tls_index));
  return tls_index[0];
}
