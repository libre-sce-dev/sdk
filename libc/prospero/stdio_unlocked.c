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

#include <stdio.h>


// Sony's libc does not have these. They lock, as the caller may hold the lock already.
int
fputs_unlocked(const char *restrict s, FILE *restrict f) {
  return fputs(s, f);
}


size_t
fread_unlocked(void *restrict p, size_t size, size_t n, FILE *restrict f) {
  return fread(p, size, n, f);
}


size_t
fwrite_unlocked(const void *restrict p, size_t size, size_t n,
                FILE *restrict f) {
  return fwrite(p, size, n, f);
}
