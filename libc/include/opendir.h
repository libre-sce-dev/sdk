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

// Included before opendir.c, see the makefile. The kernels only read a folder
// into a buffer that has room for a block of its file system, which can be larger
// than a page. opendir.c makes its buffers a multiple of DIRBLKSIZ.

#include "namespace.h"

#include <dirent.h>

#undef  DIRBLKSIZ
#define DIRBLKSIZ __sce_dirblksiz(dirp->dd_fd)

int __sce_dirblksiz(int fd);
