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

# Tests thread-local variables in a shared library, from two threads

PS5_HOST ?= ps5

ifdef PS5_HOMEBREW_SDK
    include $(PS5_HOMEBREW_SDK)/toolchain/prospero.mk
else
    $(error PS5_HOMEBREW_SDK is undefined)
endif

CFLAGS := -Wall -Werror -O2

all: eboot.bin sce_module/libtls.so

libtls.so: libtls.c
	$(CC) $(CFLAGS) -shared -o $@ $^

eboot.elf: main.c libtls.so
	$(CC) $(CFLAGS) -o $@ main.c -L. -ltls -lpthread

eboot.bin: eboot.elf
	$(ELF2SELF) $< $@

sce_module/libtls.so: libtls.so
	@mkdir -p sce_module
	$(ELF2SELF) $< $@

upload: all
	curl -T eboot.bin ftp://$(PS5_HOST):2121/mnt/usb0/test/
	curl -T sce_module/libtls.so ftp://$(PS5_HOST):2121/mnt/usb0/test/sce_module/

clean:
	rm -rf *.o *.so *.elf *.bin sce_module
