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

// System calls, for static programs. Numbers from 532 on, and 99, are Sony's own.

// libc/sce/kernel/syscall.c uses the syscall instruction of getpid(), and expects it
// 10 bytes into the function, where Sony's libkernel has it.
#define SYSCALL_ASM(name, number)                     \
  __asm__(".text\n"                                   \
          ".globl __sys_" #name "\n"                  \
          ".type __sys_" #name ", @function\n"        \
          ".p2align 4\n"                              \
          "__sys_" #name ":\n"                        \
          "  movq $" #number ", %rax\n"               \
          "  movq %rcx, %r10\n"                       \
          "  syscall\n"                               \
          "  jb .cerror\n"                            \
          "  ret\n"                                   \
          ".size __sys_" #name ", .-__sys_" #name "\n")

// Weak, as a program or libc may have a function with one of these names.
#define SYSCALL(name, number)                         \
  SYSCALL_ASM(name, number);                          \
  __asm__(".weak _" #name "\n"                        \
          ".set _" #name ", __sys_" #name "\n"        \
          ".weak " #name "\n"                         \
          ".set " #name ", __sys_" #name "\n")

SYSCALL_ASM(exit, 1);
SYSCALL(read, 3);
SYSCALL(write, 4);
SYSCALL(open, 5);
SYSCALL(close, 6);
SYSCALL(wait4, 7);
SYSCALL(unlink, 10);
SYSCALL(chdir, 12);
SYSCALL(chmod, 15);
SYSCALL(getpid, 20);
SYSCALL(setuid, 23);
SYSCALL(getuid, 24);
SYSCALL(geteuid, 25);
SYSCALL(recvmsg, 27);
SYSCALL(sendmsg, 28);
SYSCALL(recvfrom, 29);
SYSCALL(accept, 30);
SYSCALL(getpeername, 31);
SYSCALL(getsockname, 32);
SYSCALL(access, 33);
SYSCALL(chflags, 34);
SYSCALL(fchflags, 35);
SYSCALL(sync, 36);
SYSCALL(kill, 37);
SYSCALL(getppid, 39);
SYSCALL(dup, 41);
SYSCALL(getegid, 43);
SYSCALL(profil, 44);
SYSCALL(getgid, 47);
SYSCALL_ASM(getlogin, 49);
SYSCALL(sigaltstack, 53);
SYSCALL(ioctl, 54);
SYSCALL(execve, 59);
SYSCALL(msync, 65);
SYSCALL(munmap, 73);
SYSCALL(mprotect, 74);
SYSCALL(madvise, 75);
SYSCALL(mincore, 78);
SYSCALL(getgroups, 79);
SYSCALL(setgroups, 80);
SYSCALL(setitimer, 83);
SYSCALL(getitimer, 86);
SYSCALL(getdtablesize, 89);
SYSCALL(dup2, 90);
SYSCALL(fcntl, 92);
SYSCALL(select, 93);
SYSCALL(fsync, 95);
SYSCALL(setpriority, 96);
SYSCALL(connect, 98);
SYSCALL_ASM(netcontrol, 99);
SYSCALL(getpriority, 100);
SYSCALL(bind, 104);
SYSCALL(setsockopt, 105);
SYSCALL(listen, 106);
SYSCALL(gettimeofday, 116);
SYSCALL(getrusage, 117);
SYSCALL(getsockopt, 118);
SYSCALL(readv, 120);
SYSCALL(writev, 121);
SYSCALL(settimeofday, 122);
SYSCALL(fchmod, 124);
SYSCALL(setreuid, 126);
SYSCALL(setregid, 127);
SYSCALL(rename, 128);
SYSCALL(flock, 131);
SYSCALL(sendto, 133);
SYSCALL(shutdown, 134);
SYSCALL(mkdir, 136);
SYSCALL(rmdir, 137);
SYSCALL(utimes, 138);
SYSCALL(sysarch, 165);
SYSCALL(setegid, 182);
SYSCALL(seteuid, 183);
SYSCALL(stat, 188);
SYSCALL(fstat, 189);
SYSCALL(lstat, 190);
SYSCALL(fpathconf, 192);
SYSCALL(getrlimit, 194);
SYSCALL(setrlimit, 195);
SYSCALL(getdirentries, 196);
SYSCALL_ASM(sysctl, 202);
SYSCALL(mlock, 203);
SYSCALL(munlock, 204);
SYSCALL(futimes, 206);
SYSCALL(poll, 209);
SYSCALL(clock_gettime, 232);
SYSCALL(clock_settime, 233);
SYSCALL(clock_getres, 234);
SYSCALL(ktimer_create, 235);
SYSCALL(ktimer_delete, 236);
SYSCALL(ktimer_settime, 237);
SYSCALL(ktimer_gettime, 238);
SYSCALL(ktimer_getoverrun, 239);
SYSCALL(nanosleep, 240);
SYSCALL(issetugid, 253);
SYSCALL(getdents, 272);
SYSCALL(preadv, 289);
SYSCALL(pwritev, 290);
SYSCALL(getsid, 310);
SYSCALL(mlockall, 324);
SYSCALL(munlockall, 325);
SYSCALL(sched_setparam, 327);
SYSCALL(sched_getparam, 328);
SYSCALL(sched_setscheduler, 329);
SYSCALL(sched_getscheduler, 330);
SYSCALL(sched_yield, 331);
SYSCALL(sched_get_priority_max, 332);
SYSCALL(sched_get_priority_min, 333);
SYSCALL(sched_rr_get_interval, 334);
SYSCALL(sigprocmask, 340);
SYSCALL(sigsuspend, 341);
SYSCALL(sigpending, 343);
SYSCALL(sigtimedwait, 345);
SYSCALL(sigwaitinfo, 346);
SYSCALL(kqueue, 362);
SYSCALL(kevent, 363);
SYSCALL(uuidgen, 392);
SYSCALL(sendfile, 393);
SYSCALL(fstatfs, 397);
SYSCALL(ksem_close, 400);
SYSCALL(ksem_post, 401);
SYSCALL(ksem_wait, 402);
SYSCALL(ksem_trywait, 403);
SYSCALL(ksem_init, 404);
SYSCALL(ksem_open, 405);
SYSCALL(ksem_unlink, 406);
SYSCALL(ksem_getvalue, 407);
SYSCALL(ksem_destroy, 408);
SYSCALL(sigaction, 416);
SYSCALL(setcontext, 422);
SYSCALL(swapcontext, 423);
SYSCALL_ASM(sigwait, 429);
SYSCALL_ASM(thr_self, 432);
SYSCALL_ASM(thr_kill, 433);
SYSCALL(ksem_timedwait, 441);
SYSCALL(_umtx_op, 454);
SYSCALL(sigqueue, 456);
SYSCALL(rtprio_thread, 466);
SYSCALL(pread, 475);
SYSCALL(pwrite, 476);
SYSCALL(mmap, 477);
SYSCALL(lseek, 478);
SYSCALL(truncate, 479);
SYSCALL(ftruncate, 480);
SYSCALL(shm_open, 482);
SYSCALL(shm_unlink, 483);
SYSCALL(cpuset_getid, 486);
SYSCALL(cpuset_getaffinity, 487);
SYSCALL(cpuset_setaffinity, 488);
SYSCALL(openat, 499);
SYSCALL(pselect, 522);
SYSCALL_ASM(mdbg_service, 601);

__asm__(".weak _exit\n"
        ".set _exit, __sys_exit\n"
        ".weak _getlogin\n"
        ".set _getlogin, __sys_getlogin\n");


// This one returns the two files in registers.
__asm__(".text\n"
        ".globl __sys_pipe\n"
        ".type __sys_pipe, @function\n"
        ".p2align 4\n"
        "__sys_pipe:\n"
        "  movq $42, %rax\n"
        "  syscall\n"
        "  jb .cerror\n"
        "  movl %eax, (%rdi)\n"
        "  movl %edx, 4(%rdi)\n"
        "  xorl %eax, %eax\n"
        "  ret\n"
        ".size __sys_pipe, .-__sys_pipe\n"
        ".weak _pipe\n"
        ".set _pipe, __sys_pipe\n"
        ".weak pipe\n"
        ".set pipe, __sys_pipe\n");
