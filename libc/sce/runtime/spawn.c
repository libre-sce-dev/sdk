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
#include <unistd.h>

#include <sys/types.h>


pid_t __sce_spawn(int (*fn)(void*), void *arg, volatile int *error);
void __sce_spawn_exit(int error) __dead2;


// Only set in the child, which has one thread.
static int error_fd = -1;


// Of posix_spawn(), see include/posix_spawn.h.
pid_t
__sce_spawn(int (*fn)(void*), void *arg, volatile int *error) {
  int child_error;
  int fds[2];
  ssize_t n;
  pid_t pid;
  int err;

  if(pipe2(fds, O_CLOEXEC)) {
    return -1;
  }

  if(!(pid=fork())) {
    error_fd = fds[1];
    fn(arg);
    _exit(127);
  }

  err = errno;
  close(fds[1]);
  if(pid > 0) {
    // nothing comes if the child got to its new program, as that closes the pipe
    while((n=read(fds[0], &child_error, sizeof(child_error))) < 0 &&
          errno == EINTR);
    if(n == sizeof(child_error)) {
      *error = child_error;
    }
  }
  close(fds[0]);
  errno = err;

  return pid;
}


void
__sce_spawn_exit(int error) {
  write(error_fd, &error, sizeof(error));
  _exit(127);
}
