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

#ifndef _LIBC_PS4_SEARCH_H_
#define _LIBC_PS4_SEARCH_H_

// FreeBSD 11 declares these with posix_tnode, so hide the old declarations.
#define tdelete __search_h_tdelete
#define tfind   __search_h_tfind
#define tsearch __search_h_tsearch
#define twalk   __search_h_twalk
#include_next <search.h>
#undef tdelete
#undef tfind
#undef tsearch
#undef twalk

typedef struct __posix_tnode {
  void                 *key;
  struct __posix_tnode *llink, *rlink;
  signed char           balance;
} posix_tnode;

#endif /* _LIBC_PS4_SEARCH_H_ */
