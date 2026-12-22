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

TOOLCHAINS := toolchain/sce-clang.cfg \
              toolchain/sce-clang++.cfg \
              \
              toolchain/orbis.vfs \
              toolchain/orbis-clang.cfg \
              toolchain/orbis-clang++.cfg \
              toolchain/orbis.cmake \
              toolchain/orbis.ini \
              toolchain/orbis.mk \
              toolchain/orbis.sh \
              \
              toolchain/prospero.vfs \
              toolchain/prospero-clang.cfg \
              toolchain/prospero-clang++.cfg \
              toolchain/prospero.cmake \
              toolchain/prospero.ini \
              toolchain/prospero.mk \
              toolchain/prospero.sh

TOOLS := bin/sce-llvm \
         bin/sce-llvm-config \
         bin/sce-clang \
         bin/sce-clang++ \
         bin/sce-lld \
         bin/sce-pkg-config \
         bin/sce-meson \
         \
         bin/orbis-cmake \
         bin/orbis-deploy \
         bin/orbis-elf2self \
         bin/orbis-mkgp4 \
         bin/orbis-mkpkg \
         bin/orbis-mksfo \
         \
         bin/prospero-cmake \
         bin/prospero-deploy \
         bin/prospero-elf2self \
         bin/prospero-mkgp5 \
         bin/prospero-mkpkg

LDSCRIPTS := ldscripts/prospero-main.script \
             ldscripts/prospero-prx.script \
             \
             ldscripts/orbis-main.script \
             ldscripts/orbis-prx.script


.PHONY: all clean install

all:

clean:

install:
	install -d $(DESTDIR)/bin
	install -d $(DESTDIR)/toolchain
	install -d $(DESTDIR)/orbis/lib
	install -d $(DESTDIR)/prospero/lib

	install -m 755 $(TOOLS) $(DESTDIR)/bin
	install -m 644 $(TOOLCHAINS) $(DESTDIR)/toolchain

	install -m 644 ldscripts/orbis-main.script $(DESTDIR)/orbis/lib/main.script
	install -m 644 ldscripts/orbis-prx.script  $(DESTDIR)/orbis/lib/prx.script

	install -m 644 ldscripts/prospero-main.script $(DESTDIR)/prospero/lib/main.script
	install -m 644 ldscripts/prospero-prx.script  $(DESTDIR)/prospero/lib/prx.script

	ln -sf sce-llvm $(DESTDIR)/bin/llvm-ar
	ln -sf sce-llvm $(DESTDIR)/bin/llvm-nm
	ln -sf sce-llvm $(DESTDIR)/bin/llvm-objcopy
	ln -sf sce-llvm $(DESTDIR)/bin/llvm-ranlib
	ln -sf sce-llvm $(DESTDIR)/bin/llvm-strip
	ln -sf sce-llvm $(DESTDIR)/bin/clang
	ln -sf sce-llvm $(DESTDIR)/bin/clang++
	ln -sf sce-llvm $(DESTDIR)/bin/clang-cpp
	ln -sf sce-llvm $(DESTDIR)/bin/ld.lld

	ln -sf llvm-ar $(DESTDIR)/bin/orbis-ar
	ln -sf llvm-nm $(DESTDIR)/bin/orbis-nm
	ln -sf llvm-objcopy $(DESTDIR)/bin/orbis-objcopy
	ln -sf llvm-ranlib $(DESTDIR)/bin/orbis-ranlib
	ln -sf llvm-strip $(DESTDIR)/bin/orbis-strip
	ln -sf sce-clang $(DESTDIR)/bin/orbis-clang
	ln -sf sce-clang++ $(DESTDIR)/bin/orbis-clang++
	ln -sf sce-lld $(DESTDIR)/bin/orbis-ld
	ln -sf sce-pkg-config $(DESTDIR)/bin/orbis-pkg-config
	ln -sf sce-meson $(DESTDIR)/bin/orbis-meson
	ln -sf orbis-clang $(DESTDIR)/bin/orbis-as

	ln -sf llvm-ar $(DESTDIR)/bin/prospero-ar
	ln -sf llvm-nm $(DESTDIR)/bin/prospero-nm
	ln -sf llvm-objcopy $(DESTDIR)/bin/prospero-objcopy
	ln -sf llvm-ranlib $(DESTDIR)/bin/prospero-ranlib
	ln -sf llvm-strip $(DESTDIR)/bin/prospero-strip
	ln -sf sce-clang $(DESTDIR)/bin/prospero-clang
	ln -sf sce-clang++ $(DESTDIR)/bin/prospero-clang++
	ln -sf sce-lld $(DESTDIR)/bin/prospero-lld
	ln -sf sce-pkg-config $(DESTDIR)/bin/prospero-pkg-config
	ln -sf sce-meson $(DESTDIR)/bin/prospero-meson
	ln -sf prospero-clang $(DESTDIR)/bin/prospero-as
