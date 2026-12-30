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

#include <errno.h>
#include <unistd.h>

#include <sys/param.h>
#include <sys/random.h>

#define ENTROPY_MAX 256


// A system call of FreeBSD 12, which the kernels of the consoles do not have.
ssize_t
getrandom(void *buf, size_t len, unsigned int flags) {
  size_t done = 0;
  size_t n;

  if(flags & ~(GRND_NONBLOCK | GRND_RANDOM | GRND_INSECURE)) {
    errno = EINVAL;
    return -1;
  }

  while(done < len) {
    n = MIN(len - done, ENTROPY_MAX);
    if(getentropy((char*)buf + done, n)) {
      return -1;
    }
    done += n;
  }

  return done;
}
