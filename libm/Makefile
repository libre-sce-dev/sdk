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

FREEBSD := freebsd-11.4
MSUN    := $(FREEBSD)/lib/msun
LIBC    := ../libc/$(FREEBSD)/lib/libc

CFLAGS := -std=gnu99 -O2 -fPIC -fno-short-wchar -nostdinc
CFLAGS += -fno-visibility-from-dllstorageclass -fvisibility=default
CFLAGS += -fno-strict-aliasing -ffunction-sections -fdata-sections
CFLAGS += -isystem ../include/freebsd-11.4
CFLAGS += -idirafter $(shell $(CC) -print-resource-dir)/include
CFLAGS += -I$(MSUN)/x86 -I$(MSUN)/ld80 -I$(MSUN)/amd64 -I$(MSUN)/src
CFLAGS += -I$(LIBC)/include -I$(LIBC)/amd64 -MD -MP

# FreeBSD's sources are kept close to the original, so silence their warnings
CFLAGS += -w

# As in FreeBSD's makefile of libm, but do not let the compiler make fma() of
# x * y + z, which it does for the CPU of the PS5. That is not done on FreeBSD,
# and some functions count on how the product is rounded.
CFLAGS += -fno-math-errno -ffp-exception-behavior=maytrap -ffp-contract=off

SOURCES := $(shell find $(FREEBSD) -name '*.[cS]')
OBJS    := $(addsuffix .o,$(basename $(SOURCES)))

ORBIS_OBJS    := $(addprefix obj/orbis/,$(OBJS))
PROSPERO_OBJS := $(addprefix obj/prospero/,$(OBJS))


.PHONY: all clean install


all: obj/orbis/libm.a obj/prospero/libm.a

obj/orbis/libm.a: $(ORBIS_OBJS)
obj/prospero/libm.a: $(PROSPERO_OBJS)

obj/orbis/libm.a obj/prospero/libm.a:
	rm -f $@
	$(AR) -qcs $@ $^

obj/orbis/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-scei-ps4 -c $(CFLAGS) -o $@ $<

obj/orbis/%.o: %.S Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-scei-ps4 -c $(CFLAGS) -o $@ $<

obj/prospero/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-sie-ps5 -c $(CFLAGS) -o $@ $<

obj/prospero/%.o: %.S Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-sie-ps5 -c $(CFLAGS) -o $@ $<

clean:
	rm -rf obj

install: all
	install -d $(DESTDIR)/orbis/lib
	install -d $(DESTDIR)/prospero/lib
	install -m 644 obj/orbis/libm.a $(DESTDIR)/orbis/lib
	install -m 644 obj/prospero/libm.a $(DESTDIR)/prospero/lib

-include $(ORBIS_OBJS:.o=.d) $(PROSPERO_OBJS:.o=.d)
