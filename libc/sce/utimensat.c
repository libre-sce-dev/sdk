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
#include <fcntl.h>
#include <time.h>

#include <sys/stat.h>
#include <sys/time.h>


// Get the times in microseconds. Returns 1 if there is nothing to change.
static int
get_times(const struct timespec *times, const struct stat *st,
          struct timeval *tv) {
  const struct timespec *old[2] = {&st->st_atim, &st->st_mtim};
  struct timeval now;

  if(times[0].tv_nsec == UTIME_OMIT && times[1].tv_nsec == UTIME_OMIT) {
    return 1;
  }
  if(gettimeofday(&now, 0)) {
    return -1;
  }
  for(int i=0; i<2; i++) {
    if(times[i].tv_nsec == UTIME_NOW) {
      tv[i] = now;
    } else if(times[i].tv_nsec == UTIME_OMIT) {
      TIMESPEC_TO_TIMEVAL(&tv[i], old[i]);
    } else if(times[i].tv_nsec < 0 || times[i].tv_nsec > 999999999) {
      errno = EINVAL;
      return -1;
    } else {
      TIMESPEC_TO_TIMEVAL(&tv[i], &times[i]);
    }
  }

  return 0;
}


static int
is_now(const struct timespec *times) {
  return !times || (times[0].tv_nsec == UTIME_NOW &&
                    times[1].tv_nsec == UTIME_NOW);
}


// The kernels do not have these system calls.
int
utimensat(int fd, const char *path, const struct timespec times[2], int flag) {
  struct timeval tv[2];
  struct timeval *tvp = 0;
  struct stat st;
  int err;

  if(flag & ~AT_SYMLINK_NOFOLLOW) {
    errno = EINVAL;
    return -1;
  }
  if(!is_now(times)) {
    if(fstatat(fd, path, &st, flag)) {
      return -1;
    }
    if((err=get_times(times, &st, tv))) {
      return err < 0 ? -1 : 0;
    }
    tvp = tv;
  }
  if(!flag) {
    return futimesat(fd, path, tvp);
  }
  if(fd == AT_FDCWD || path[0] == '/') {
    return lutimes(path, tvp);
  }
  errno = ENOTSUP;

  return -1;
}


int
futimens(int fd, const struct timespec times[2]) {
  struct timeval tv[2];
  struct stat st;
  int err;

  if(is_now(times)) {
    return futimes(fd, 0);
  }
  if(fstat(fd, &st)) {
    return -1;
  }
  if((err=get_times(times, &st, tv))) {
    return err < 0 ? -1 : 0;
  }

  return futimes(fd, tv);
}
