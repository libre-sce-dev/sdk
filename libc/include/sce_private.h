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

// Included before every source of FreeBSD's libc, see the makefile. It maps the
// private names that FreeBSD's libraries use between them, to what libkernel or
// sce/ has. With this, the sources themselves hardly need changes.

#ifndef _SCE_PRIVATE_H_
#define _SCE_PRIVATE_H_

#ifndef __ASSEMBLER__

// There is no /bin/sh, so the functions that run a shell use $SHELL, if set.
#include <paths.h>
#undef  _PATH_BSHELL
#define _PATH_BSHELL __shell_path()
const char *__shell_path(void);

#define _dup                dup
#define _fsync              fsync
#define _getlogin           getlogin
#define _kevent             kevent
#define _poll               poll
#define _select             select
#define _socket             __sce_socket
#define _socketpair         socketpair
#define _usleep             usleep
#define _waitpid            waitpid
#define __sys_ktimer_create     ktimer_create
#define __sys_ktimer_delete     ktimer_delete
#define __sys_ktimer_getoverrun ktimer_getoverrun
#define __sys_ktimer_gettime    ktimer_gettime
#define __sys_ktimer_settime    ktimer_settime
#define __sys_recvmsg       recvmsg
#define __sys_sendmsg       sendmsg
#define __sys_sigaction     _sigaction
#define __sys_sigprocmask   _sigprocmask
#define __sys_thr_kill      thr_kill
#define __sys_thr_self      thr_self

#define ___pthread_cleanup_pop_imp     __pthread_cleanup_pop_imp
#define ___pthread_cleanup_push_imp    __pthread_cleanup_push_imp
#define _once                          pthread_once
#define _pthread_atfork                pthread_atfork
#define _pthread_attr_destroy          pthread_attr_destroy
#define _pthread_attr_getguardsize     pthread_attr_getguardsize
#define _pthread_attr_getinheritsched  pthread_attr_getinheritsched
#define _pthread_attr_getschedparam    pthread_attr_getschedparam
#define _pthread_attr_getschedpolicy   pthread_attr_getschedpolicy
#define _pthread_attr_getscope         pthread_attr_getscope
#define _pthread_attr_getstackaddr     pthread_attr_getstackaddr
#define _pthread_attr_getstacksize     pthread_attr_getstacksize
#define _pthread_attr_init             pthread_attr_init
#define _pthread_attr_setdetachstate   pthread_attr_setdetachstate
#define _pthread_attr_setguardsize     pthread_attr_setguardsize
#define _pthread_attr_setinheritsched  pthread_attr_setinheritsched
#define _pthread_attr_setschedparam    pthread_attr_setschedparam
#define _pthread_attr_setschedpolicy   pthread_attr_setschedpolicy
#define _pthread_attr_setscope         pthread_attr_setscope
#define _pthread_attr_setstackaddr     pthread_attr_setstackaddr
#define _pthread_attr_setstacksize     pthread_attr_setstacksize
#define _pthread_cond_broadcast        pthread_cond_broadcast
#define _pthread_cond_init             pthread_cond_init
#define _pthread_cond_wait             pthread_cond_wait
#define _pthread_create                pthread_create
#define _pthread_equal                 pthread_equal
#define _pthread_getname_np            pthread_getname_np
#define _pthread_getspecific           pthread_getspecific
#define _pthread_key_create            pthread_key_create
#define _pthread_key_delete            pthread_key_delete
#define _pthread_kill                  pthread_kill
#define _pthread_main_np               pthread_main_np
#define _pthread_mutex_destroy         pthread_mutex_destroy
#define _pthread_mutex_init            pthread_mutex_init
#define _pthread_mutex_lock            pthread_mutex_lock
#define _pthread_mutex_trylock         pthread_mutex_trylock
#define _pthread_mutex_unlock          pthread_mutex_unlock
#define _pthread_mutexattr_destroy     pthread_mutexattr_destroy
#define _pthread_mutexattr_init        pthread_mutexattr_init
#define _pthread_mutexattr_settype     pthread_mutexattr_settype
#define _pthread_once                  pthread_once
#define _pthread_rwlock_destroy        pthread_rwlock_destroy
#define _pthread_rwlock_init           pthread_rwlock_init
#define _pthread_rwlock_rdlock         pthread_rwlock_rdlock
#define _pthread_rwlock_unlock         pthread_rwlock_unlock
#define _pthread_rwlock_wrlock         pthread_rwlock_wrlock
#define _pthread_self                  pthread_self
#define _pthread_setspecific           pthread_setspecific

#endif /* __ASSEMBLER__ */
#endif /* _SCE_PRIVATE_H_ */
