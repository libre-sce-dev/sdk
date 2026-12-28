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

// Included before every source of FreeBSD, see the makefile. It maps private names
// of FreeBSD's libraries to what there is in here, so that the sources hardly need
// changes.

#ifndef _SCE_PRIVATE_H_
#define _SCE_PRIVATE_H_

#ifndef __ASSEMBLER__

// Versions of symbols are only for shared libraries.
#include <sys/cdefs.h>
#undef  __sym_compat
#undef  __sym_default
#define __sym_compat(sym, impl, verid)
#define __sym_default(sym, impl, verid)

// See sce/interposing.c
#define __libc_interposing      __libkernel_interposing
#define __libc_interposing_slot __libkernel_interposing_slot

// libc has it without the underscore
#define _socket socket

// The __sysctl() of libc calls sysctl(), so do not call that one.
#define __sysctl __sys_sysctl

// libc has these too, but they do not work before its constructor has run.
#define syscall      __sys_syscall
#define thr_exit     __sys_thr_exit
#define thr_kill     __sys_thr_kill
#define thr_new      __sys_thr_new
#define thr_self     __sys_thr_self
#define thr_set_name __sys_thr_set_name
#define thr_wake     __sys_thr_wake

// Everything in here gets its memory from FreeBSD's thr_malloc.c, and not from the
// malloc() of libc. See sce/tls_malloc.c.
#define malloc      __thr_malloc
#define calloc      __thr_calloc
#define realloc     __thr_realloc
#define free        __thr_free
#define strdup      __thr_strdup
#define npagesizes  __thr_npagesizes
#define pagesizes   __thr_pagesizes

#define __je_bootstrap_malloc __sce_tls_malloc
#define __je_bootstrap_free   __thr_free

struct pthread;
void __thr_malloc_prefork(struct pthread *);
void __thr_malloc_postfork(struct pthread *);

// Of libc, as the child has more to do. See libc/sce/runtime/fork.c.
#define __sys_fork _Fork

#endif /* __ASSEMBLER__ */
#endif /* _SCE_PRIVATE_H_ */
