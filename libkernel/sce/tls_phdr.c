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

#include <sys/types.h>
#include <sys/elf.h>


// From the linker script
extern char __tls_start[], __tls_data_end[], __tls_end[], __tls_align[];

const Elf_Phdr* __sce_tls_phdr(void);


// The linker leaves out sections that are empty, which the script counts on.
static _Thread_local char data __attribute__((used)) = 1;
static _Thread_local char bss __attribute__((used));


// Used by tls.c, as the program headers are not in memory.
const Elf_Phdr*
__sce_tls_phdr(void) {
  static Elf_Phdr phdr = {.p_type = PT_TLS};

  phdr.p_vaddr = (Elf_Addr)__tls_start;
  phdr.p_filesz = __tls_data_end - __tls_start;
  phdr.p_memsz = __tls_end - __tls_start;
  phdr.p_align = (Elf_Addr)__tls_align;

  return &phdr;
}
