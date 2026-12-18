/* Copyright (C) 2024 John Törnblom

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

#include <time.h>

struct tm* localtime_s(const time_t*, struct tm*);


// Sony's libc only has the function of C11 for this, which knows the time zone.
struct tm*
localtime_r(const time_t *restrict timep, struct tm *restrict result) {
  return localtime_s(timep, result);
}
