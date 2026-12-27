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

#include <stdlib.h>
#include <string.h>
#include <strings.h>


// The files of libc that load a locale compare its name with "C" and "POSIX",
// and are made to use this one instead of strcmp(), see the makefile. The
// consoles do not come with FreeBSD's locales, so every locale that uses UTF-8
// is the C locale, unless there is a folder with locales.
int
__sce_locale_strcmp(const char *name, const char *other) {
  const char *enc;

  if(!strcmp(other, "C") && !getenv("PATH_LOCALE") &&
     (enc=strrchr(name, '.')) &&
     (!strcasecmp(enc, ".UTF-8") || !strcasecmp(enc, ".UTF8"))) {
    return 0;
  }

  return strcmp(name, other);
}
