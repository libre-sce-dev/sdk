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

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "tmpdir.h"


char*
tempnam(const char *dir, const char *pfx) {
  char tmpdir[100] = "";
  const char *dirs[3];
  char path[PATH_MAX];

  __tmpdir(tmpdir, sizeof(tmpdir));
  dirs[0] = issetugid() ? 0 : getenv("TMPDIR");
  dirs[1] = dir;
  dirs[2] = tmpdir;

  for(int i=0; i<3; i++) {
    if(!dirs[i] || !*dirs[i]) {
      continue;
    }
    if(snprintf(path, sizeof(path), "%s/%sXXXXXX", dirs[i],
                pfx ? pfx : "tmp.") < sizeof(path) && mktemp(path)) {
      return strdup(path);
    }
  }

  return 0;
}
