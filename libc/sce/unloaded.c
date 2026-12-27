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

#include <link.h>

#include "libc_private.h"


// Handlers for atexit() and destructors of thread_local variables are not to be
// called if their code is in a library that is gone. Each library has a libc of
// its own here, so it only has handlers of its own, which are there as long as
// it is.
int
_rtld_addr_phdr(const void *addr, struct dl_phdr_info *info) {
  return 1;
}


int
__sce_phdr_match_addr(struct dl_phdr_info *info, const void *addr) {
  return 1;
}
