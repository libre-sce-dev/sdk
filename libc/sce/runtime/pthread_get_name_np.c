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

#include <string.h>

#include <pthread.h>
#include <pthread_np.h>


int pthread_getname_np(pthread_t, char *);


// Sony's function has no limit; names have 31 characters at most.
void
pthread_get_name_np(pthread_t thread, char *name, size_t len) {
  char buf[64] = {0};

  if(pthread_getname_np(thread, buf)) {
    buf[0] = 0;
  }
  strlcpy(name, buf, len);
}
