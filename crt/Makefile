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

CFLAGS := -std=c11 -O1
CFLAGS += -ffreestanding -fno-builtin -nostdlib -fPIC
CFLAGS += -fno-visibility-from-dllstorageclass
CFLAGS += -Wall -Werror

EMPTY_OBJS     := crti.o crtn.o crtbegin.o crtend.o crtbeginS.o crtendS.o crtbeginT.o
ORBIS_OBJS     := crt1-orbis.o crtbeginS-orbis.o
PROSPERO_OBJS  := crt1-prospero.o crtbeginS-prospero.o


.PHONY: all clean install


all: $(ORBIS_OBJS) $(PROSPERO_OBJS) 

crt1-orbis.o: crt1.c rtld.h
	$(CC) -target x86_64-scei-ps4 -c $(CFLAGS) -o $@ $<

crtbeginS-orbis.o: crtS.c rtld.h
	$(CC) -target x86_64-scei-ps4 -c $(CFLAGS) -o $@ $<

crt1-prospero.o: crt1.c rtld.h
	$(CC) -target x86_64-sie-ps5 -c $(CFLAGS) -o $@ $<

crtbeginS-prospero.o: crtS.c rtld.h
	$(CC) -target x86_64-sie-ps5 -c $(CFLAGS) -o $@ $<

%.o:
	$(AR) -rsc $@

clean:
	rm -f *.o

install: $(EMPTY_OBJS) $(ORBIS_OBJS) $(PROSPERO_OBJS)
	install -d $(DESTDIR)/orbis/lib
	install -d $(DESTDIR)/prospero/lib
	install $(EMPTY_OBJS) $(DESTDIR)/orbis/lib
	install $(EMPTY_OBJS) $(DESTDIR)/prospero/lib
	install crt1-orbis.o $(DESTDIR)/orbis/lib/crt1.o
	install crtbeginS-orbis.o $(DESTDIR)/orbis/lib/crtbeginS.o
	install crt1-prospero.o $(DESTDIR)/prospero/lib/crt1.o
	install crtbeginS-prospero.o $(DESTDIR)/prospero/lib/crtbeginS.o
