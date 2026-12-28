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

extern char **environ;
extern const char *__progname;


// Called by crt1.c, with the arguments that the kernel puts on the stack.
void
_init_env(long *ap) {
  char **argv = (char**)&ap[1];
  long argc = ap[0];

  // libkernel has these two variables, but it is up to libc to set them
  environ = argv + argc + 1;

  if(argc > 0 && argv[0]) {
    __progname = argv[0];
    for(const char *s=argv[0]; *s; s++) {
      if(*s == '/') {
        __progname = s + 1;
      }
    }
  }
}
