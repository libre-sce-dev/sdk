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

PS4_HOST ?= ps4
PS4_PORT ?= 9021

PS5_HOST ?= ps5
PS5_PORT ?= 9021

ifndef LIBRE_SCE_SDK
    $(error LIBRE_SCE_SDK is undefined)
endif

CFLAGS := -Wall -Werror -lexecinfo

all: libc_sys_test-ps4.self libc_sys_test_static-ps4.self
all: libc_sys_test-ps5.self libc_sys_test_static-ps5.self

libc_sys_test-ps4.elf: main.c
	$(LIBRE_SCE_SDK)/bin/orbis-clang $(CFLAGS) -o $@ $^

libc_sys_test-ps4.self: libc_sys_test-ps4.elf
	$(LIBRE_SCE_SDK)/bin/orbis-elf2self  $^ $@

libc_sys_test_static-ps4.elf: main.c
	$(LIBRE_SCE_SDK)/bin/orbis-clang $(CFLAGS) -static -o $@ $^

libc_sys_test_static-ps4.self: libc_sys_test_static-ps4.elf
	$(LIBRE_SCE_SDK)/bin/orbis-elf2self  $^ $@

libc_sys_test-ps5.elf: main.c
	$(LIBRE_SCE_SDK)/bin/prospero-clang $(CFLAGS) -o $@ $^

libc_sys_test-ps5.self: libc_sys_test-ps5.elf
	$(LIBRE_SCE_SDK)/bin/prospero-elf2self  $^ $@

libc_sys_test_static-ps5.elf: main.c
	$(LIBRE_SCE_SDK)/bin/prospero-clang $(CFLAGS) -static -o $@ $^

libc_sys_test_static-ps5.self: libc_sys_test_static-ps5.elf
	$(LIBRE_SCE_SDK)/bin/prospero-elf2self  $^ $@

test-ps4: libc_sys_test-ps4.self
	$(LIBRE_SCE_SDK)/bin/orbis-deploy -h $(PS4_HOST) -p $(PS4_PORT) $^

test-ps4-static: libc_sys_test_static-ps4.self
	$(LIBRE_SCE_SDK)/bin/orbis-deploy -h $(PS4_HOST) -p $(PS4_PORT) $^

test-ps5: libc_sys_test-ps5.self
	$(LIBRE_SCE_SDK)/bin/prospero-deploy -h $(PS5_HOST) -p $(PS5_PORT) $^

test-ps5-static: libc_sys_test_static-ps5.self
	$(LIBRE_SCE_SDK)/bin/prospero-deploy -h $(PS5_HOST) -p $(PS5_PORT) $^

clean:
	rm -f *.o *.elf *.self
