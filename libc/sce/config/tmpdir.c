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

#include <paths.h>
#include <stdio.h>

#include <sys/stat.h>


const char* sceKernelGetFsSandboxRandomWord(void);

const char* __sce_tmpdir(void);


// The folder for temporary files, see include/tmpdir.h: the one outside of the
// sandbox, or else the one inside.
const char*
__sce_tmpdir(void) {
  static char buf[100];
  const char *word;
  struct stat st;

  if(!stat("/user", &st)) {
    return "/user/temp/common_temp/";
  }
  if(!(word=sceKernelGetFsSandboxRandomWord())) {
    return _PATH_TMP;
  }
  snprintf(buf, sizeof(buf), "/%s/common_temp/", word);

  return buf;
}
