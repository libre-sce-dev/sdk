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

F := freebsd-11.4
L := $(F)/lib/libc

CFLAGS := -std=gnu99 -O2 -fPIC -fno-builtin -fno-short-wchar -nostdinc
CFLAGS += -fno-visibility-from-dllstorageclass -fvisibility=default
CFLAGS += -fno-strict-aliasing -ffunction-sections -fdata-sections
CFLAGS += -isystem ../include/freebsd-11.4 -isystem ../include/freebsd-13.1
CFLAGS += -idirafter $(shell $(CC) -print-resource-dir)/include

SCE_CFLAGS := $(CFLAGS) -Wall -Werror -Wno-pointer-sign -Iinclude
SCE_CFLAGS += -I$(L)/include -I$(L)/locale -Isce

# FreeBSD's sources are kept close to the original, so silence their warnings
FREEBSD_CFLAGS := $(CFLAGS) -w
FREEBSD_CFLAGS += -include include/sce_private.h
FREEBSD_CFLAGS += -Iinclude -I$(L)/include -I$(L)/amd64 -I$(L)/locale
FREEBSD_CFLAGS += -I$(L)/stdtime -I$(L)/gen -I$(L)/resolv -I$(L)/net
FREEBSD_CFLAGS += -I$(L)/stdio -I$(L)/string -I$(L)/regex
FREEBSD_CFLAGS += -I$(F)/contrib/gdtoa -I$(F)/contrib/tzcode/stdtime
FREEBSD_CFLAGS += -I$(F)/contrib/libc-vis -I$(F)/contrib/libc-pwcache
FREEBSD_CFLAGS += -I$(F)/lib/libutil -I$(F)/contrib/jemalloc/include
FREEBSD_CFLAGS += -DNLS -DINET6 -DPOSIX_MISTAKE -D__DBINTERFACE_PRIVATE
FREEBSD_CFLAGS += -DMALLOC_PRODUCTION

ORBIS_CFLAGS    := -target x86_64-scei-ps4
PROSPERO_CFLAGS := -target x86_64-sie-ps5

OBJS          := $(addsuffix .o,$(basename $(addprefix $(F)/,$(FREEBSD_SOURCES)) $(SCE_SOURCES)))
ORBIS_OBJS    := $(addprefix obj/orbis/,$(OBJS) $(ORBIS_SOURCES:.c=.o))
PROSPERO_OBJS := $(addprefix obj/prospero/,$(OBJS) $(PROSPERO_SOURCES:.c=.o))

ORBIS_LIBM_OBJS    := $(addprefix obj/orbis/$(F)/,$(addsuffix .o,$(basename $(LIBM_SOURCES))))
PROSPERO_LIBM_OBJS := $(addprefix obj/prospero/$(F)/,$(addsuffix .o,$(basename $(LIBM_SOURCES))))

LIBS := obj/orbis/libc.a obj/orbis/libm.a
LIBS += obj/prospero/libc.a obj/prospero/libm.a

EMPTY_LIBS := libdl.a libpthread.a libexecinfo.a

# Clang links PS5 programs with this one, in place of which there is libc.a
EMPTY_LIBS += libc_stub_weak.a

.PHONY: all clean install

all: $(LIBS) $(EMPTY_LIBS)

obj/orbis/libc.a: $(ORBIS_OBJS)
obj/prospero/libc.a: $(PROSPERO_OBJS)
obj/orbis/libm.a: $(ORBIS_LIBM_OBJS)
obj/prospero/libm.a: $(PROSPERO_LIBM_OBJS)

$(LIBS):
	rm -f $@
	$(AR) -qcs $@ $^

# Part of libc.a
$(EMPTY_LIBS):
	$(AR) -rcs $@

# Flags for single files, most of them in place of a change to the source.

# The time zone in the settings of the console, see sce/timezone.c.
%/stdtime/localtime.o: EXTRA := -fwrapv -Dgetenv=__sce_tz_getenv

# The C locale uses UTF-8, see sce/unicode.c and sce/locale_name.c.
%/locale/setrunelocale.o: EXTRA := \
	-D_none_init=_UTF8_init -Dstrcmp=__sce_locale_strcmp
%/locale/collate.o %/locale/ldpart.o: EXTRA := -Dstrcmp=__sce_locale_strcmp

# See sce/cxa_thread_atexit.c and sce/unloaded.c.
%/stdlib/cxa_thread_atexit_impl.o: EXTRA := \
	-D__cxa_thread_atexit_impl=__cxa_thread_atexit_unused \
	-D__cxa_thread_atexit_hidden=__cxa_thread_atexit_real
%/stdlib/cxa_thread_atexit_impl.o %/stdlib/atexit.o: \
	EXTRA += -D__elf_phdr_match_addr=__sce_phdr_match_addr

# FreeBSD's libc.so does not export this name, but a libc.a has no such thing, so
# programs would clash with it.
%/nls/msgcat.o: EXTRA := -Dcache=__msgcat_cache

# See sce/malloc_conf.c and sce/malloc.c.
%/src/jemalloc.o: EXTRA := -Dreadlink=__sce_malloc_readlink \
	-include include/je_malloc.h
# See sce/malloc_pages.c.
%/src/pages.o: EXTRA := \
	-Dmmap=__sce_malloc_mmap -Dmunmap=__sce_malloc_munmap
%/gen/__xuname.o: EXTRA := -Dsysctl=__sce_uname_sysctl
%/gen/opendir.o: EXTRA := -include include/opendir.h
%/net/getifaddrs.o: EXTRA := -include include/getifaddrs.h
%/gen/posix_spawn.o: EXTRA := -include include/posix_spawn.h
%/stdio/freopen.o: EXTRA := -D_fcntl=__sce_fcntl

# As in FreeBSD's makefile of libm, but do not let the compiler make fma() of
# x * y + z, which it does for the CPU of the PS5. That is not done on FreeBSD,
# and some functions count on how the product is rounded.
$(ORBIS_LIBM_OBJS) $(PROSPERO_LIBM_OBJS): EXTRA := \
	-fbuiltin -fno-math-errno \
	-ffp-exception-behavior=maytrap -ffp-contract=off \
	-I$(F)/lib/msun/x86 -I$(F)/lib/msun/ld80 -I$(F)/lib/msun/amd64 \
	-I$(F)/lib/msun/src

$(ORBIS_OBJS) $(ORBIS_LIBM_OBJS): TARGET_CFLAGS := $(ORBIS_CFLAGS)
$(PROSPERO_OBJS) $(PROSPERO_LIBM_OBJS): TARGET_CFLAGS := $(PROSPERO_CFLAGS)
$(ORBIS_OBJS) $(PROSPERO_OBJS): Makefile
$(ORBIS_LIBM_OBJS) $(PROSPERO_LIBM_OBJS): Makefile

define RULES
obj/$(1)/$(F)/%.o: $(F)/%.c
	@mkdir -p $$(@D)
	$$(CC) $$(TARGET_CFLAGS) $$(FREEBSD_CFLAGS) $$(EXTRA) -I$$(<D) -MD -MP -c -o $$@ $$<

obj/$(1)/$(F)/%.o: $(F)/%.S
	@mkdir -p $$(@D)
	$$(CC) $$(TARGET_CFLAGS) $$(FREEBSD_CFLAGS) -MD -MP -c -o $$@ $$<

obj/$(1)/%.o: %.c
	@mkdir -p $$(@D)
	$$(CC) $$(TARGET_CFLAGS) $$(SCE_CFLAGS) -MD -MP -c -o $$@ $$<
endef

$(eval $(call RULES,orbis))
$(eval $(call RULES,prospero))

clean:
	rm -rf obj *.a *.o

install: all
	install -d $(DESTDIR)/orbis/lib
	install -d $(DESTDIR)/prospero/lib
	install -m 644 obj/orbis/libc.a obj/orbis/libm.a $(DESTDIR)/orbis/lib
	install -m 644 obj/prospero/libc.a obj/prospero/libm.a $(DESTDIR)/prospero/lib
	install -m 644 $(EMPTY_LIBS) $(DESTDIR)/orbis/lib
	install -m 644 $(EMPTY_LIBS) $(DESTDIR)/prospero/lib

-include $(ORBIS_OBJS:.o=.d) $(PROSPERO_OBJS:.o=.d)
-include $(ORBIS_LIBM_OBJS:.o=.d) $(PROSPERO_LIBM_OBJS:.o=.d)
