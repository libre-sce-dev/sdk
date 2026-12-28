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

// Included before the files of stdio that make temporary files, see the makefile.
// There is no /tmp, and an app has its own folder, see sce/config/tmpdir.c.

#include <paths.h>
#include <stdio.h>

#undef  _PATH_TMP
#define _PATH_TMP __sce_tmpdir()

#undef  P_tmpdir
#define P_tmpdir __sce_tmpdir()

const char* __sce_tmpdir(void);
