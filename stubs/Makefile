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

CFLAGS := -ffreestanding -fno-builtin -nostdlib -fPIC
CFLAGS += -target $(TARGET) -fno-plt -fno-stack-protector
CFLAGS += -Wall -Werror -fvisibility-nodllstorageclass=default

SPRXS   := $(wildcard $(CONSOLE)/*.sprx)
SOURCES := $(wildcard $(CONSOLE)/*.c)
SHARED  := $(patsubst $(CONSOLE)/%.c,$(O)/%.so,$(SOURCES))

# Payloads usually run in a process with libkernel_web
ifeq ($(PLATFORM),$(CONSOLE)-homebrew)
LIBKERNEL := libkernel.so
else
LIBKERNEL := libkernel_web.so
endif

NID_DB     := aerolib.csv
NID_DB_URL := https://raw.githubusercontent.com/zecoxao/sce_symbols/main/$(NID_DB)

.PHONY: all stubs clean install

all: $(SHARED)

# Generates the .c and .ver files from .sprx files in the folder of the console
stubs: $(NID_DB)
	for F in $(SPRXS:.sprx=); do \
		$(PYTHON) genstub.py $$F.sprx > $$F.c.tmp && \
		mv $$F.c.tmp $$F.c || { rm -f $$F.c.tmp; exit 1; }; \
		$(PYTHON) genstub.py --version-script $$F.sprx > $$F.ver.tmp && \
		mv $$F.ver.tmp $$F.ver || { rm -f $$F.ver.tmp; exit 1; }; \
	done

$(NID_DB):
	wget -O $@ $(NID_DB_URL)

$(O)/%.o: $(CONSOLE)/%.c
	@mkdir -p $(@D)
	$(CC) -c $(CFLAGS) -o $@ $<

.SECONDEXPANSION:
$(O)/%.so: $(O)/%.o $$(wildcard $(CONSOLE)/$$*.ver)
	$(LD) -m elf_x86_64 -shared -soname $*.sprx \
	      $(addprefix --version-script=,$(filter %.ver,$^)) -o $@ $<

clean:
	rm -rf $(O) $(NID_DB)

install: $(SHARED)
	install -d $(DESTDIR)/target/lib
	install $(SHARED) $(DESTDIR)/target/lib
ifeq ($(CONSOLE),ps5)
# clang links these by default on the PS5
	ln -sf $(LIBKERNEL) $(DESTDIR)/target/lib/libkernel_stub_weak.so
	ln -sf libSceLibcInternal.so $(DESTDIR)/target/lib/libc_stub_weak.so
endif
