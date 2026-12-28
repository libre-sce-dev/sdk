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

# On FreeBSD, unwind.c is used instead of builtin.c, but it needs the unwinder of
# C++. symtab.c, for the names of functions, needs libelf.

FREEBSD := freebsd-11.4

CFLAGS := -std=gnu99 -O2 -fPIC -fno-builtin -fno-short-wchar -nostdinc
CFLAGS += -fno-visibility-from-dllstorageclass -fvisibility=default
CFLAGS += -fno-strict-aliasing -ffunction-sections -fdata-sections
CFLAGS += -isystem ../include/freebsd-11.4
CFLAGS += -idirafter $(shell $(CC) -print-resource-dir)/include
CFLAGS += -MD -MP

# FreeBSD's sources are kept close to the original, so silence their warnings
CFLAGS += -w

SOURCES := $(shell find $(FREEBSD) -name '*.c')
OBJS    := $(SOURCES:.c=.o)

ORBIS_OBJS    := $(addprefix obj/orbis/,$(OBJS))
PROSPERO_OBJS := $(addprefix obj/prospero/,$(OBJS))


.PHONY: all clean install


all: obj/orbis/libexecinfo.a obj/prospero/libexecinfo.a

obj/orbis/libexecinfo.a: $(ORBIS_OBJS)
obj/prospero/libexecinfo.a: $(PROSPERO_OBJS)

obj/orbis/libexecinfo.a obj/prospero/libexecinfo.a:
	rm -f $@
	$(AR) -qcs $@ $^

obj/orbis/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-scei-ps4 -c $(CFLAGS) -o $@ $<

obj/prospero/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(CC) -target x86_64-sie-ps5 -c $(CFLAGS) -o $@ $<

clean:
	rm -rf obj

install: all
	install -d $(DESTDIR)/orbis/lib
	install -d $(DESTDIR)/prospero/lib
	install -m 644 obj/orbis/libexecinfo.a $(DESTDIR)/orbis/lib
	install -m 644 obj/prospero/libexecinfo.a $(DESTDIR)/prospero/lib

-include $(ORBIS_OBJS:.o=.d) $(PROSPERO_OBJS:.o=.d)
