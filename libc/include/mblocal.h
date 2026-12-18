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

#ifndef _MBLOCAL_H_
#define _MBLOCAL_H_

#include <wchar.h>

#include "xlocale_private.h"

// Stands in for FreeBSD's: there is only one locale here, which uses UTF-8.
typedef size_t (*mbrtowc_pfn_t)(wchar_t *__restrict, const char *__restrict,
                                size_t, mbstate_t *__restrict);
typedef size_t (*wcrtomb_pfn_t)(char *__restrict, wchar_t,
                                mbstate_t *__restrict);

size_t __mbsnrtowcs_std(wchar_t *__restrict, const char **__restrict, size_t,
                        size_t, mbstate_t *__restrict, mbrtowc_pfn_t);
size_t __wcsnrtombs_std(char *__restrict, const wchar_t **__restrict, size_t,
                        size_t, mbstate_t *__restrict, wcrtomb_pfn_t);

#endif /* _MBLOCAL_H_ */
