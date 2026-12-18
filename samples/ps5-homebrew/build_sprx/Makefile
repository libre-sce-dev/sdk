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

PS5_HOST ?= ps5
PS5_PORT ?= 9021

ifdef PS5_HOMEBREW_SDK
    include $(PS5_HOMEBREW_SDK)/toolchain/prospero.mk
else
    $(error PS5_HOMEBREW_SDK is undefined)
endif

CFLAGS := -Wall -Werror

all: main.self libtest.sprx

main.elf: main.c
	$(CC) $(CFLAGS) -o $@ $^

main.self: main.elf
	$(ELF2SELF)  $^ $@

libtest.so: libtest.c
	$(CC) $(CFLAGS) -shared -o $@ $^

libtest.sprx: libtest.so
	$(ELF2SELF)  $^ $@

clean:
	rm -f *.o *.elf *.self *.so *.sprx

test: main.self
	$(DEPLOY) -h $(PS5_HOST) -p $(PS5_PORT) $^

upload: libtest.sprx
	curl -T $^ ftp://$(PS5_HOST):2121/data/
