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

#ifndef _COLLATE_H_
#define _COLLATE_H_

#include "xlocale_private.h"

// Stands in for FreeBSD's: without collation tables, its code compares the characters.
#define XLC_COLLATE 0

struct xlocale_collate {
  int __collate_load_error;
};

static const struct xlocale_collate __no_collate = {1};

static const struct {
  const struct xlocale_collate *components[1];
} __c_locale = {{&__no_collate}};

#undef __get_locale
#define __get_locale() (&__c_locale)

#define __wcollate_range_cmp(c1, c2)       ((int)(c1) - (int)(c2))
#define __collate_range_cmp(table, c1, c2) ((int)(c1) - (int)(c2))

#endif /* _COLLATE_H_ */
