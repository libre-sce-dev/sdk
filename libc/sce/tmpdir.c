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

#include <sys/stat.h>

#include "tmpdir.h"


const char* sceKernelGetFsSandboxRandomWord(void);


// There is no /tmp: use the folder outside of the sandbox, or else the one inside.
int
__tmpdir(char *buf, size_t size) {
  const char *word;
  struct stat st;
  int n;

  if(!stat("/user", &st)) {
    n = snprintf(buf, size, "/user/temp/common_temp");
  } else if((word=sceKernelGetFsSandboxRandomWord())) {
    n = snprintf(buf, size, "/%s/common_temp", word);
  } else {
    return -1;
  }

  return n < 0 || (size_t)n >= size ? -1 : 0;
}
