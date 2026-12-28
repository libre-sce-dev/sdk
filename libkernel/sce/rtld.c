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

#include <sys/mman.h>
#include <sys/ucontext.h>
#include <link.h>


// What libthr calls of the runtime linker, which static programs do not have.

void _rtld_thread_init(void *);
void _rtld_atfork_pre(int *);
void _rtld_atfork_post(int *);
int _rtld_get_stack_prot(void);
int _rtld_is_dlopened(void *);
int __elf_phdr_match_addr(struct dl_phdr_info *, void *);


void
_rtld_thread_init(void *info) {
}


void
_rtld_atfork_pre(int *locks) {
}


void
_rtld_atfork_post(int *locks) {
}


int
_rtld_get_stack_prot(void) {
  return PROT_READ | PROT_WRITE;
}


int
_rtld_is_dlopened(void *addr) {
  return 0;
}


// Whether an address is in a library that is being unloaded.
int
__elf_phdr_match_addr(struct dl_phdr_info *info, void *addr) {
  return 0;
}


// The ucontext_t of the consoles has room for all registers, so there is nothing to
// add to what getcontext() saves.

int
__getcontextx_size(void) {
  return sizeof(ucontext_t);
}


int
__fillcontextx2(char *ctx) {
  return 0;
}
