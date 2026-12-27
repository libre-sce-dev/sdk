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

// On FreeBSD 11.4, this is sys/sched.h. The last two functions are of FreeBSD
// 13, and here for programs that were written for Linux.

#ifndef _SCE_SCHED_H_
#define _SCE_SCHED_H_

#include <sys/cdefs.h>
#include <sys/types.h>
#include <sys/sched.h>

#if __BSD_VISIBLE
#include <sys/_cpuset.h>

__BEGIN_DECLS

int sched_getaffinity(pid_t pid, size_t size, cpuset_t *cpuset);
int sched_setaffinity(pid_t pid, size_t size, const cpuset_t *cpuset);

__END_DECLS
#endif

#endif /* _SCE_SCHED_H_ */
