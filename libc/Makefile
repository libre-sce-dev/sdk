#   Copyright (C) 2026 John Törnblom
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
include sources.mk

FREEBSD := freebsd-11.4
LIBC    := $(FREEBSD)/lib/libc

CFLAGS := -std=gnu99 -O2 -fPIC -fno-builtin -fno-short-wchar -nostdinc
CFLAGS += -fno-visibility-from-dllstorageclass -fvisibility=default
CFLAGS += -fno-strict-aliasing -ffunction-sections -fdata-sections
CFLAGS += -isystem ../include/freebsd-11.4 -isystem ../include/freebsd-13.1
CFLAGS += -idirafter $(shell $(CC) -print-resource-dir)/include
CFLAGS += -MD -MP -Iinclude

SCE_CFLAGS := $(CFLAGS) -Wall -Werror -Wno-pointer-sign
SCE_CFLAGS += -I$(LIBC)/include -I$(LIBC)/locale -I$(LIBC)/resolv

# FreeBSD's sources are kept close to the original, so silence their warnings
FREEBSD_CFLAGS := $(CFLAGS) -w -include include/sce_private.h
FREEBSD_CFLAGS += -DNLS -DINET6 -DPOSIX_MISTAKE -D__DBINTERFACE_PRIVATE
FREEBSD_CFLAGS += -DMALLOC_PRODUCTION
FREEBSD_CFLAGS += -I$(LIBC)/include
FREEBSD_CFLAGS += -I$(LIBC)/amd64
FREEBSD_CFLAGS += -I$(LIBC)/locale
FREEBSD_CFLAGS += -I$(LIBC)/resolv
FREEBSD_CFLAGS += -I$(LIBC)/stdtime
FREEBSD_CFLAGS += -I$(LIBC)/stdio
FREEBSD_CFLAGS += -I$(FREEBSD)/contrib/gdtoa
FREEBSD_CFLAGS += -I$(FREEBSD)/contrib/tzcode/stdtime
FREEBSD_CFLAGS += -I$(FREEBSD)/contrib/libc-vis
FREEBSD_CFLAGS += -I$(FREEBSD)/contrib/jemalloc/include

LIBC_OBJS := $(addprefix $(FREEBSD)/,$(FREEBSD_SOURCES)) $(SCE_SOURCES)
LIBC_OBJS := $(addsuffix .o,$(basename $(LIBC_OBJS)))
LIBM_OBJS := $(addprefix $(FREEBSD)/,$(addsuffix .o,$(basename $(LIBM_SOURCES))))

ORBIS_LIBC_OBJS := $(addprefix obj/orbis/,$(LIBC_OBJS) $(ORBIS_SOURCES:.c=.o))
ORBIS_LIBM_OBJS := $(addprefix obj/orbis/,$(LIBM_OBJS))

PROSPERO_LIBC_OBJS := $(addprefix obj/prospero/,$(LIBC_OBJS) $(PROSPERO_SOURCES:.c=.o))
PROSPERO_LIBM_OBJS := $(addprefix obj/prospero/,$(LIBM_OBJS))

ORBIS_LIBS    := obj/orbis/libc.a obj/orbis/libm.a
PROSPERO_LIBS := obj/prospero/libc.a obj/prospero/libm.a

# Part of libc.a
EMPTY_LIBS := libdl.a libpthread.a libexecinfo.a

# Clang links PS5 programs with this one, in place of which there is libc.a
EMPTY_LIBS += libc_stub_weak.a


.PHONY: all clean install


all: $(ORBIS_LIBS) $(PROSPERO_LIBS) $(EMPTY_LIBS)

obj/orbis/libc.a: $(ORBIS_LIBC_OBJS)
obj/orbis/libm.a: $(ORBIS_LIBM_OBJS)
obj/prospero/libc.a: $(PROSPERO_LIBC_OBJS)
obj/prospero/libm.a: $(PROSPERO_LIBM_OBJS)

$(ORBIS_LIBS) $(PROSPERO_LIBS):
	rm -f $@
	$(AR) -qcs $@ $^

$(EMPTY_LIBS):
	$(AR) -rcs $@

obj/orbis/$(FREEBSD)/%.o: $(FREEBSD)/%.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-scei-ps4 -c $(FREEBSD_CFLAGS) $(EXTRA) -I$(<D) -o $@ $<

obj/orbis/$(FREEBSD)/%.o: $(FREEBSD)/%.S Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-scei-ps4 -c $(FREEBSD_CFLAGS) -o $@ $<

obj/orbis/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-scei-ps4 -c $(SCE_CFLAGS) -o $@ $<

obj/prospero/$(FREEBSD)/%.o: $(FREEBSD)/%.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-sie-ps5 -c $(FREEBSD_CFLAGS) $(EXTRA) -I$(<D) -o $@ $<

obj/prospero/$(FREEBSD)/%.o: $(FREEBSD)/%.S Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-sie-ps5 -c $(FREEBSD_CFLAGS) -o $@ $<

obj/prospero/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-sie-ps5 -c $(SCE_CFLAGS) -o $@ $<

# Flags for single files, most of them in place of a change to the source.

# The time zone in the settings of the console, see sce/config/timezone.c.
%/stdtime/localtime.o: EXTRA := -fwrapv -Dgetenv=__sce_tz_getenv

# The C locale uses UTF-8, see sce/config/unicode.c and sce/config/locale_name.c.
%/locale/setrunelocale.o: EXTRA := \
	-D_none_init=_UTF8_init -Dstrcmp=__sce_locale_strcmp
%/locale/collate.o %/locale/ldpart.o: EXTRA := -Dstrcmp=__sce_locale_strcmp

# See sce/runtime/cxa_thread_atexit.c and sce/runtime/unloaded.c.
%/stdlib/cxa_thread_atexit_impl.o: EXTRA := \
	-D__cxa_thread_atexit_impl=__cxa_thread_atexit_unused \
	-D__cxa_thread_atexit_hidden=__cxa_thread_atexit_real
%/stdlib/cxa_thread_atexit_impl.o %/stdlib/atexit.o: \
	EXTRA += -D__elf_phdr_match_addr=__sce_phdr_match_addr

# FreeBSD's libc.so does not export this name, but a libc.a has no such thing, so
# programs would clash with it.
%/nls/msgcat.o: EXTRA := -Dcache=__msgcat_cache

# See sce/malloc/malloc_conf.c and sce/malloc/malloc.c.
%/src/jemalloc.o: EXTRA := -Dreadlink=__sce_malloc_readlink \
	-include include/je_malloc.h
# See sce/malloc/malloc_pages.c.
%/src/pages.o: EXTRA := \
	-Dmmap=__sce_malloc_mmap -Dmunmap=__sce_malloc_munmap
%/gen/__xuname.o: EXTRA := -Dsysctl=__sce_uname_sysctl
%/gen/opendir.o: EXTRA := -include include/opendir.h
%/gen/semctl.o: EXTRA := -DNO_COMPAT7
%/net/getifaddrs.o: EXTRA := -include include/getifaddrs.h
%/resolv/res_init.o: EXTRA := -include include/res_init.h
# See sce/config/nameservers.c.
%/resolv/res_state.o: EXTRA := -Dstat=__sce_stat_resconf
%/net/getaddrinfo.o %/net/gethostbydns.o %/net/gethostbyht.o \
%/net/getprotoent.o %/net/getservent.o: EXTRA := -include include/etc.h
%/gen/posix_spawn.o: EXTRA := -include include/posix_spawn.h
%/gen/dup3.o %/stdio/freopen.o: EXTRA := -D_fcntl=__sce_fcntl
%/stdio/tempnam.o %/stdio/tmpfile.o %/stdio/tmpnam.o: \
	EXTRA := -include include/tmpdir.h
%/sys/futimens.o %/sys/utimensat.o: EXTRA := -include include/utimensat.h

# As in FreeBSD's makefile of libm, but do not let the compiler make fma() of
# x * y + z, which it does for the CPU of the PS5. That is not done on FreeBSD,
# and some functions count on how the product is rounded.
$(ORBIS_LIBM_OBJS) $(PROSPERO_LIBM_OBJS): EXTRA := \
	-fbuiltin -fno-math-errno \
	-ffp-exception-behavior=maytrap -ffp-contract=off \
	-I$(FREEBSD)/lib/msun/x86 -I$(FREEBSD)/lib/msun/ld80 -I$(FREEBSD)/lib/msun/amd64 \
	-I$(FREEBSD)/lib/msun/src

clean:
	rm -rf obj *.a

install: all
	install -d $(DESTDIR)/orbis/lib
	install -d $(DESTDIR)/prospero/lib
	install -m 644 $(ORBIS_LIBS) $(EMPTY_LIBS) $(DESTDIR)/orbis/lib
	install -m 644 $(PROSPERO_LIBS) $(EMPTY_LIBS) $(DESTDIR)/prospero/lib

-include $(ORBIS_LIBC_OBJS:.o=.d) $(ORBIS_LIBM_OBJS:.o=.d)
-include $(PROSPERO_LIBC_OBJS:.o=.d) $(PROSPERO_LIBM_OBJS:.o=.d)
