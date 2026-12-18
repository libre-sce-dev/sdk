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

# Tests that the constructors of a shared library run when it is loaded

PS5_HOST ?= ps5

ifdef PS5_HOMEBREW_SDK
    include $(PS5_HOMEBREW_SDK)/toolchain/prospero.mk
else
    $(error PS5_HOMEBREW_SDK is undefined)
endif

CFLAGS := -Wall -Werror

all: eboot.bin sce_module/libinit.so

libinit.so: libinit.c
	$(CC) $(CFLAGS) -shared -o $@ $^

eboot.elf: main.c libinit.so
	$(CC) $(CFLAGS) -o $@ main.c -L. -linit

eboot.bin: eboot.elf
	$(ELF2SELF) $< $@

sce_module/libinit.so: libinit.so
	@mkdir -p sce_module
	$(ELF2SELF) $< $@

upload: all
	curl -T eboot.bin ftp://$(PS5_HOST):2121/mnt/usb0/test/
	curl -T sce_module/libinit.so ftp://$(PS5_HOST):2121/mnt/usb0/test/sce_module/

clean:
	rm -rf *.o *.so *.elf *.bin sce_module
