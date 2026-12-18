/* Copyright (C) 2024 John Törnblom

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

int __sys_dynlib_load_prx(const char* path, const char* args[], unsigned int* handle, int flags);
int sceKernelDlsym(unsigned int handle, const char* symbol, void* addr);


int main() {
  unsigned int handle = 0;
  int (*libtest)(void) = 0;

  if(__sys_dynlib_load_prx("/data/libtest.sprx", 0, &handle, 0) < 0) {
    perror("__sys_dynlib_load_prx");
    return -1;
  }

  printf("handle=%d\n", handle);
  if(sceKernelDlsym(handle, "libtest", &libtest) < 0) {
    perror("sceKernelDlsym");
    return -1;
  }

  printf("libtest: %d\n", libtest());

  return 0;
}
