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

#include <errno.h>

#include <sys/stat.h>


// The size of the blocks that folders are read in, see include/opendir.h.
int
__sce_dirblksiz(int fd) {
  int err = errno;
  struct stat st;

  if(fstat(fd, &st) || st.st_blksize < 1024) {
    errno = err;
    return 1024;
  }

  return st.st_blksize;
}
