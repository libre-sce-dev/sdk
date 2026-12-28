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

// A static program: it uses no libraries, not even libc, so it has to call the
// kernel itself. The kernels only allow that for programs that are static.

#define SYS_exit  1
#define SYS_write 4


static long
syscall3(long number, long a, long b, long c) {
  long ret;

  __asm__ volatile("syscall"
                   : "=a"(ret), "+d"(c)
                   : "a"(number), "D"(a), "S"(b)
                   : "rcx", "r8", "r9", "r10", "r11", "memory", "cc");

  return ret;
}


__attribute__((force_align_arg_pointer)) void
_start(void) {
  static const char msg[] = "Hello, world!\n";

  syscall3(SYS_write, 1, (long)msg, sizeof(msg) - 1);
  syscall3(SYS_exit, 0, 0, 0);
  __builtin_trap();
}
