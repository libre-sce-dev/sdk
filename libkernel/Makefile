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

# libkernel.a, for static programs. Others use the libkernel of the console, see
# stubs/.

FREEBSD := freebsd-11.4
LIBC    := ../libc/$(FREEBSD)/lib/libc

CFLAGS := -std=gnu99 -O2 -fPIC -fno-builtin -fno-short-wchar -nostdinc
CFLAGS += -fno-visibility-from-dllstorageclass -fvisibility=default
CFLAGS += -fno-strict-aliasing -ffunction-sections -fdata-sections
CFLAGS += -isystem ../include/freebsd-11.4 -isystem ../include/freebsd-13.1
CFLAGS += -idirafter $(shell $(CC) -print-resource-dir)/include
CFLAGS += -I$(LIBC)/include -I$(LIBC)/amd64 -MD -MP
CFLAGS += -I../libc/$(FREEBSD)/contrib/tzcode/stdtime

SCE_CFLAGS := $(CFLAGS) -Wall -Werror

# FreeBSD's sources are kept close to the original, so silence their warnings
FREEBSD_CFLAGS := $(CFLAGS) -w -include include/sce_private.h
FREEBSD_CFLAGS += -DPTHREAD_KERNEL -D_PTHREADS_INVARIANTS
FREEBSD_CFLAGS += -I$(FREEBSD)/lib/libc/amd64
FREEBSD_CFLAGS += -I$(FREEBSD)/lib/libthr/arch/amd64/include
FREEBSD_CFLAGS += -I$(FREEBSD)/lib/libthr/thread
FREEBSD_CFLAGS += -I$(FREEBSD)/lib/libthread_db
FREEBSD_CFLAGS += -I$(FREEBSD)/libexec/rtld-elf

SOURCES := $(shell find $(FREEBSD) -name '*.[cS]') $(wildcard sce/*.c)
OBJS    := $(addsuffix .o,$(basename $(SOURCES)))

ORBIS_OBJS    := $(addprefix obj/orbis/,$(OBJS))
PROSPERO_OBJS := $(addprefix obj/prospero/,$(OBJS))


.PHONY: all clean install


all: obj/orbis/libkernel.a obj/prospero/libkernel.a

obj/orbis/libkernel.a: $(ORBIS_OBJS)
obj/prospero/libkernel.a: $(PROSPERO_OBJS)

obj/orbis/libkernel.a obj/prospero/libkernel.a:
	rm -f $@
	$(AR) -qcs $@ $^

obj/orbis/$(FREEBSD)/%.o: $(FREEBSD)/%.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-scei-ps4 -c $(FREEBSD_CFLAGS) $(EXTRA) -o $@ $<

obj/orbis/$(FREEBSD)/%.o: $(FREEBSD)/%.S Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-scei-ps4 -c $(FREEBSD_CFLAGS) -o $@ $<

obj/orbis/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-scei-ps4 -c $(SCE_CFLAGS) -o $@ $<

obj/prospero/$(FREEBSD)/%.o: $(FREEBSD)/%.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-sie-ps5 -c $(FREEBSD_CFLAGS) $(EXTRA) -o $@ $<

obj/prospero/$(FREEBSD)/%.o: $(FREEBSD)/%.S Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-sie-ps5 -c $(FREEBSD_CFLAGS) -o $@ $<

obj/prospero/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-sie-ps5 -c $(SCE_CFLAGS) -o $@ $<

# See sce/early_malloc.c
%/gen/tls.o: EXTRA := -D__je_bootstrap_malloc=__sce_early_malloc

# These run before the canary is set.
%/gen/tls.o %/gen/auxv.o %/secure/stack_protector.o: EXTRA += -fno-stack-protector

clean:
	rm -rf obj

install: all
	install -d $(DESTDIR)/orbis/lib
	install -d $(DESTDIR)/prospero/lib
	install -m 644 obj/orbis/libkernel.a $(DESTDIR)/orbis/lib
	install -m 644 obj/prospero/libkernel.a $(DESTDIR)/prospero/lib

-include $(ORBIS_OBJS:.o=.d) $(PROSPERO_OBJS:.o=.d)
