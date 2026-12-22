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

#ifndef _TMPDIR_H_
#define _TMPDIR_H_

#include <stddef.h>

// Put the folder for temporary files in the given buffer.
int __tmpdir(char *buf, size_t size) __attribute__((visibility("hidden")));

#endif /* _TMPDIR_H_ */
