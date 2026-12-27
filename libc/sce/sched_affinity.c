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
#include <sched.h>
#include <string.h>

#include <sys/param.h>
#include <sys/cpuset.h>


// These came with FreeBSD 13, on top of what the kernels have.
int
sched_setaffinity(pid_t pid, size_t size, const cpuset_t *cpuset) {
  cpuset_t set;

  if(size > sizeof(set)) {
    errno = EINVAL;
    return -1;
  }
  memset(&set, 0, sizeof(set));
  memcpy(&set, cpuset, size);

  return cpuset_setaffinity(CPU_LEVEL_WHICH, CPU_WHICH_PID, pid ? pid : -1,
                            sizeof(set), &set);
}


int
sched_getaffinity(pid_t pid, size_t size, cpuset_t *cpuset) {
  if(size < sizeof(cpuset_t)) {
    errno = EINVAL;
    return -1;
  }
  memset(cpuset, 0, size);

  return cpuset_getaffinity(CPU_LEVEL_WHICH, CPU_WHICH_PID, pid ? pid : -1,
                            sizeof(cpuset_t), cpuset);
}
