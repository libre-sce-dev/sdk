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

#include <sys/types.h>
#include <sys/umtx.h>
#include <errno.h>
#include <time.h>

int _umtx_op_err(void *, int, u_long, void *, void *);


// Returns the error, and leaves errno alone.
static int
umtx_op(void *obj, int op, u_long val, void *uaddr, void *uaddr2) {
  register void *r10 __asm__("r10") = uaddr;
  register void *r8 __asm__("r8") = uaddr2;
  long ret = 454;

  __asm__ volatile("syscall"
                   : "+a"(ret), "+r"(r10), "+r"(r8), "+d"(val)
                   : "D"(obj), "S"((long)op)
                   : "rcx", "r9", "r11", "memory", "cc");

  return ret;
}


// In place of FreeBSD's _umtx_op_err.S, for the timeouts of the PS4.
int
_umtx_op_err(void *obj, int op, u_long val, void *uaddr, void *uaddr2) {
#ifdef __ORBIS__
  // A timeout is always a timespec, with the time that is left.
  if((size_t)uaddr == sizeof(struct _umtx_time) && uaddr2) {
    const struct _umtx_time *t = uaddr2;
    struct timespec left = t->_timeout;
    struct timespec now;

    if(t->_flags & UMTX_ABSTIME) {
      if(clock_gettime(t->_clockid, &now)) {
        return EINVAL;
      }
      left.tv_sec -= now.tv_sec;
      left.tv_nsec -= now.tv_nsec;
      if(left.tv_nsec < 0) {
        left.tv_sec--;
        left.tv_nsec += 1000000000;
      }
    }
    if(left.tv_sec < 0 || (!left.tv_sec && !left.tv_nsec)) {
      return ETIMEDOUT;
    }

    return umtx_op(obj, op, val, 0, &left);
  }
#endif

  return umtx_op(obj, op, val, uaddr, uaddr2);
}
