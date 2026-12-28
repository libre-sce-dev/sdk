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

#include <errno.h>
#include <time.h>


// The kernels do not have this system call. Returns the error, and does not set
// errno. If somebody changes the time during a sleep until a given time, that is
// not noticed before the sleep ends.
int
clock_nanosleep(clockid_t clock, int flags, const struct timespec *time,
                struct timespec *left) {
  struct timespec now;
  struct timespec ts;
  int saved = errno;
  int err;

  switch(clock) {
  case CLOCK_REALTIME:
  case CLOCK_REALTIME_PRECISE:
  case CLOCK_REALTIME_FAST:
  case CLOCK_SECOND:
  case CLOCK_MONOTONIC:
  case CLOCK_MONOTONIC_PRECISE:
  case CLOCK_MONOTONIC_FAST:
  case CLOCK_UPTIME:
  case CLOCK_UPTIME_PRECISE:
  case CLOCK_UPTIME_FAST:
    break;
  case CLOCK_VIRTUAL:
  case CLOCK_PROF:
  case CLOCK_PROCESS_CPUTIME_ID:
    return ENOTSUP;
  default:
    return EINVAL;
  }

  if(time->tv_nsec < 0 || time->tv_nsec >= 1000000000) {
    return EINVAL;
  }

  if(!(flags & TIMER_ABSTIME)) {
    err = nanosleep(time, left) ? errno : 0;
    errno = saved;
    return err;
  }

  for(;;) {
    if(clock_gettime(clock, &now)) {
      err = errno;
      break;
    }
    ts.tv_sec = time->tv_sec - now.tv_sec;
    ts.tv_nsec = time->tv_nsec - now.tv_nsec;
    if(ts.tv_nsec < 0) {
      ts.tv_sec--;
      ts.tv_nsec += 1000000000;
    }
    if(ts.tv_sec < 0 || (!ts.tv_sec && !ts.tv_nsec)) {
      err = 0;
      break;
    }
    if(nanosleep(&ts, 0)) {
      err = errno;
      break;
    }
  }
  errno = saved;

  return err;
}
