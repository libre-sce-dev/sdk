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

#include <unistd.h>


// The address of a syscall instruction in libkernel, which the kernel insists on.
static __attribute__((used)) char *syscall_insn;


static void __attribute__((used, constructor(101)))
__syscall_init(void) {
  syscall_insn = (char*)getpid + 0xa;
}


long __attribute__((naked))
__syscall(long number, ...) {
  __asm__("  mov %rdi, %rax\n"
          "  mov %rsi, %rdi\n"
          "  mov %rdx, %rsi\n"
          "  mov %rcx, %rdx\n"
          "  mov %r8,  %r10\n"
          "  mov %r9,  %r8\n"
          "  mov 8(%rsp), %r9\n"
          "  jmp *syscall_insn(%rip)\n");
}


// For syscalls.c: the number is in %rax, and the arguments are in their usual registers.
long __attribute__((naked, visibility("hidden")))
__syscall_direct(void) {
  __asm__("  mov %rcx, %r10\n"
          "  jmp *syscall_insn(%rip)\n");
}


int __attribute__((naked))
syscall(int number, ...) {
  __asm__("  mov %edi, %edi\n" // zero-extend the number
          "  jmp __syscall\n");
}
