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

NID_DB     := aerolib.csv
NID_DB_URL := https://raw.githubusercontent.com/zecoxao/sce_symbols/main/$(NID_DB)

CFLAGS := -ffreestanding -fno-builtin -nostdlib -fPIC
CFLAGS += -fno-plt -fno-stack-protector
CFLAGS += -Wall -Werror -fvisibility-nodllstorageclass=default

ORBIS_SPRXS   := $(wildcard orbis/*.sprx)
ORBIS_SOURCES := $(wildcard orbis/*.c)
ORBIS_STUBS   := $(ORBIS_SPRXS:.sprx=.c)
ORBIS_SHARED  := $(ORBIS_SOURCES:.c=.so)

PROSPERO_SPRXS   := $(wildcard prospero/*.sprx)
PROSPERO_SOURCES := $(wildcard prospero/*.c)
PROSPERO_STUBS   := $(PROSPERO_SPRXS:.sprx=.c)
PROSPERO_SHARED  := $(PROSPERO_SOURCES:.c=.so)

.PHONY: all clean install

all: $(ORBIS_SOURCES) $(ORBIS_SHARED) $(PROSPERO_SOURCES) $(PROSPERO_SHARED)

stubs: $(NID_DB) $(ORBIS_STUBS) $(PROSPERO_STUBS)

$(NID_DB):
	wget -O $@ $(NID_DB_URL)

%.c: %.sprx
	$(PYTHON) genstub.py $< > $@
	$(PYTHON) genstub.py --version-script $^ > $*.ver

orbis/%.o: orbis/%.c
	$(CC) -target x86_64-sce-ps4 -c $(CFLAGS) -o $@ $^

orbis/%.so: orbis/%.o
	$(LD) -m elf_x86_64 -shared -soname $*.sprx --version-script orbis/$*.ver -o $@ $<

prospero/%.o: prospero/%.c
	$(CC) -target x86_64-sie-ps5 -c $(CFLAGS) -o $@ $^

prospero/%.so: prospero/%.o
	$(LD) -m elf_x86_64 -shared -soname $*.sprx --version-script prospero/$*.ver -o $@ $<

clean:
	rm -f orbis/*.o orbis/*.so prospero/*.o prospero/*.so

install: $(ORBIS_SHARED) $(PROSPERO_SHARED)
	install -d $(DESTDIR)/orbis/lib
	install -d $(DESTDIR)/prospero/lib
	install $(ORBIS_SHARED) $(DESTDIR)/orbis/lib
	install $(PROSPERO_SHARED) $(DESTDIR)/prospero/lib

	ln -sf libSceLibcInternal.so $(DESTDIR)/prospero/lib/libc_stub_weak.so
	ln -sf libkernel.so $(DESTDIR)/prospero/lib/libkernel_stub_weak.so
