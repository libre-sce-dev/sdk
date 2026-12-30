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

#pragma once

#include <stdarg.h>
#include <stdio.h>

int sceKernelDebugOutText(int channel, const char *text);


// To stdout, and to the kernel log, as nobody sees the stdout of an installed app.
__attribute__((format(printf, 1, 2))) static void
print(const char *fmt, ...) {
  char buf[256];
  va_list args;

  va_start(args, fmt);
  vsnprintf(buf, sizeof(buf), fmt, args);
  va_end(args);

  fputs(buf, stdout);
  fflush(stdout);
  sceKernelDebugOutText(0, buf);
}
