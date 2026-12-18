# Copyright (C) 2026 John Törnblom
#
# This file is free software; you can redistribute it and/or modify it
# under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; see the file COPYING. If not see
# <http://www.gnu.org/licenses/>.

include ../Makefile.inc

CFLAGS :=

# Our own code
SRCS += __flt_rounds.c \
        accept4.c \
        asctime_r.c \
        backtrace.c \
        ctime_r.c \
        dirfd.c \
        faccessat.c \
        fflush_unlocked.c \
        fputc_unlocked.c \
        fork.c \
        grp.c \
        localtime.c \
        netdb.c \
        nl_langinfo.c \
        no-locale.c \
        passwd.c \
        pipe2.c \
        posix_fadvise.c \
        ppoll.c \
        qsort_r.c \
        readlinkat.c \
        recvfrom.c \
        semctl.c \
        socket.c \
        socketpair.c \
        syscall.c \
        syscalls.c \
        syslog.c \
        tmpdir.c \
        tmpfile.c \
        tmpnam.c \
        unicode.c \
        vdprintf.c

# Our own code for one console or platform; PS5 payloads have dlopen() in their startup code
SRCS += $(wildcard $(CONSOLE)/*.c $(PLATFORM)/*.c)

# Imported code, see the README
SRCS += freebsd-11.4/lib/libc/amd64/gen/_setjmp.S \
        freebsd-11.4/lib/libc/compat-43/killpg.c \
        freebsd-11.4/lib/libc/gen/__xuname.c \
        freebsd-11.4/lib/libc/gen/arc4random.c \
        freebsd-11.4/lib/libc/gen/assert.c \
        freebsd-11.4/lib/libc/gen/ctermid.c \
        freebsd-11.4/lib/libc/gen/exec.c \
        freebsd-11.4/lib/libc/gen/fdevname.c \
        freebsd-11.4/lib/libc/gen/fts.c \
        freebsd-11.4/lib/libc/gen/ftw.c \
        freebsd-11.4/lib/libc/gen/getloadavg.c \
        freebsd-11.4/lib/libc/gen/getmntinfo.c \
        freebsd-11.4/lib/libc/gen/glob.c \
        freebsd-11.4/lib/libc/gen/initgroups.c \
        freebsd-11.4/lib/libc/gen/isatty.c \
        freebsd-11.4/lib/libc/gen/lockf.c \
        freebsd-11.4/lib/libc/gen/nftw.c \
        freebsd-11.4/lib/libc/gen/pmadvise.c \
        freebsd-11.4/lib/libc/gen/popen.c \
        freebsd-11.4/lib/libc/gen/readpassphrase.c \
        freebsd-11.4/lib/libc/gen/recvmmsg.c \
        freebsd-11.4/lib/libc/gen/scandir.c \
        freebsd-11.4/lib/libc/gen/sendmmsg.c \
        freebsd-11.4/lib/libc/gen/sethostname.c \
        freebsd-11.4/lib/libc/gen/termios.c \
        freebsd-11.4/lib/libc/gen/times.c \
        freebsd-11.4/lib/libc/gen/ttyname.c \
        freebsd-11.4/lib/libc/gen/valloc.c \
        freebsd-11.4/lib/libc/locale/ctype.c \
        freebsd-11.4/lib/libc/locale/mbsnrtowcs.c \
        freebsd-11.4/lib/libc/locale/wcsnrtombs.c \
        freebsd-11.4/lib/libc/net/if_indextoname.c \
        freebsd-11.4/lib/libc/net/if_nameindex.c \
        freebsd-11.4/lib/libc/net/if_nametoindex.c \
        freebsd-11.4/lib/libc/net/sockatmark.c \
        freebsd-11.4/lib/libc/regex/regcomp.c \
        freebsd-11.4/lib/libc/regex/regerror.c \
        freebsd-11.4/lib/libc/regex/regexec.c \
        freebsd-11.4/lib/libc/regex/regfree.c \
        freebsd-11.4/lib/libc/stdio/dprintf.c \
        freebsd-11.4/lib/libc/stdio/mktemp.c \
        freebsd-11.4/lib/libc/stdio/setbuffer.c \
        freebsd-11.4/lib/libc/stdio/tempnam.c \
        freebsd-11.4/lib/libc/stdlib/ptsname.c \
        freebsd-11.4/lib/libc/stdlib/reallocarray.c \
        freebsd-11.4/lib/libc/stdlib/system.c \
        freebsd-11.4/lib/libc/stdlib/tdelete.c \
        freebsd-11.4/lib/libc/stdlib/tfind.c \
        freebsd-11.4/lib/libc/stdlib/tsearch.c \
        freebsd-11.4/lib/libc/stdlib/twalk.c \
        freebsd-11.4/lib/libc/stdtime/strptime.c \
        freebsd-11.4/lib/libc/stdtime/timelocal.c \
        freebsd-11.4/lib/libc/string/ffs.c \
        freebsd-11.4/lib/libc/string/ffsl.c \
        freebsd-11.4/lib/libc/string/ffsll.c \
        freebsd-11.4/lib/libc/string/fls.c \
        freebsd-11.4/lib/libc/string/flsll.c \
        freebsd-11.4/lib/libc/string/memccpy.c \
        freebsd-11.4/lib/libc/string/memmem.c \
        freebsd-11.4/lib/libc/string/stpncpy.c \
        freebsd-11.4/lib/libc/string/strcasecmp.c \
        freebsd-11.4/lib/libc/string/strcasestr.c \
        freebsd-11.4/lib/libc/string/strchrnul.c \
        freebsd-11.4/lib/libc/string/strsignal.c \
        freebsd-11.4/lib/libc/string/swab.c \
        freebsd-11.4/lib/libc/string/wcsdup.c \
        freebsd-11.4/lib/libc/sys/futimens.c \
        freebsd-11.4/lib/libc/sys/utimensat.c \
        freebsd-11.4/lib/libstdthreads/call_once.c \
        freebsd-11.4/lib/libstdthreads/cnd.c \
        freebsd-11.4/lib/libstdthreads/mtx.c \
        freebsd-11.4/lib/libstdthreads/thrd.c \
        freebsd-11.4/lib/libstdthreads/tss.c \
        freebsd-11.4/lib/libutil/login_tty.c \
        freebsd-11.4/lib/libutil/pty.c
SRCS += freebsd-13.1/lib/libc/gen/sched_getaffinity.c \
        freebsd-13.1/lib/libc/gen/sched_setaffinity.c
SRCS += musl-1.2.5/src/regex/fnmatch.c \
        musl-1.2.5/src/time/gmtime.c
SRCS += netbsd-8.0/tools/compat/getline.c

ifeq ($(CONSOLE),ps4)
SRCS += freebsd-9.3/lib/libc/locale/wctype.c
endif

# The headers of the PS4 do not declare the last three
ifeq ($(CONSOLE),ps5)
SRCS += freebsd-11.4/lib/libc/locale/wctype.c \
        freebsd-11.4/lib/libc/string/timingsafe_bcmp.c \
        freebsd-11.4/lib/libc/string/timingsafe_memcmp.c \
        freebsd-11.4/sys/libkern/explicit_bzero.c
endif

# Payloads have no thread-local storage, so clang emulates it
ifeq ($(PLATFORM),$(CONSOLE)-payload)
SRCS += llvm-20.1.8/compiler-rt/lib/builtins/emutls.c
CFLAGS += -femulated-tls
endif

# The name of an object file includes the folder of its source
OBJS := $(addprefix $(O)/,$(addsuffix .o,$(basename $(SRCS))))
LIBS := $(addprefix $(O)/,libc.a libdl.a libpthread.a libexecinfo.a)

CFLAGS += -target $(TARGET) -fPIC -O1
CFLAGS += -fvisibility-nodllstorageclass=default
CFLAGS += -iquote . -iquote include -iquote ../crt
CFLAGS += -iquote freebsd-11.4/lib/libc/include
CFLAGS += -iquote freebsd-11.4/lib/libc/stdtime
CFLAGS += -iquote freebsd-11.4/contrib/tzcode/stdtime
CFLAGS += -nobuiltininc
CFLAGS += $(addprefix -isystem ,$(wildcard $(CONSOLE)/include) $(INCDIRS))

.PHONY: all clean install

all: $(LIBS)

$(O)/libc.a: $(OBJS)
	rm -f $@
	$(AR) -rsc $@ $^

# Everything is in libc.a, but build systems look for these too
$(O)/libdl.a $(O)/libpthread.a $(O)/libexecinfo.a:
	@mkdir -p $(@D)
	$(AR) -rsc $@

# Warnings about our own code only
OWN := $(filter-out freebsd-% llvm-% musl-% netbsd-%,$(SRCS))
$(addprefix $(O)/,$(OWN:.c=.o)): CFLAGS += -Wall

$(O)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) -c $(CFLAGS) -MD -MP -o $@ $<

$(O)/%.o: %.S
	@mkdir -p $(@D)
	$(CC) -c $(CFLAGS) -MD -MP -o $@ $<

# As on Android, free thread-local storage after the destructors of C++ have run
$(O)/llvm-20.1.8/compiler-rt/lib/builtins/emutls.o: CFLAGS += -D__BIONIC__

ifeq ($(PLATFORM),ps4-payload)
$(O)/ps4-payload/dlfcn.o: CFLAGS += -DPS4_PAYLOAD
endif

$(OBJS): Makefile ../Makefile.inc

-include $(OBJS:.o=.d)

clean:
	rm -rf $(O)

install: $(LIBS)
	install -d $(DESTDIR)/target/lib
	install $(LIBS) $(DESTDIR)/target/lib
