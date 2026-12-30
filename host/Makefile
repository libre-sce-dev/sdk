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
         \
         bin/orbis-elf2self \
         bin/orbis-mkgp4 \
         bin/orbis-mkparam \
         bin/orbis-mkpkg \
         \
         bin/prospero-elf2self \
         bin/prospero-mkdds \
         bin/prospero-mkgp5 \
         bin/prospero-mkparam \
         bin/prospero-mkpkg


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
	install -m 644 ldscripts/orbis-static.script $(DESTDIR)/orbis/lib/static.script

	install -m 644 ldscripts/prospero-main.script $(DESTDIR)/prospero/lib/main.script
	install -m 644 ldscripts/prospero-prx.script  $(DESTDIR)/prospero/lib/prx.script
	install -m 644 ldscripts/prospero-static.script $(DESTDIR)/prospero/lib/static.script

	for F in llvm-ar llvm-nm llvm-objcopy llvm-ranlib llvm-strip \
	         clang clang++ clang-cpp ld.lld; do \
		ln -sf sce-llvm $(DESTDIR)/bin/$$F || exit 1; \
	done

	for F in ar nm objcopy ranlib strip; do \
		ln -sf llvm-$$F $(DESTDIR)/bin/orbis-$$F || exit 1; \
		ln -sf llvm-$$F $(DESTDIR)/bin/prospero-$$F || exit 1; \
	done

	ln -sf orbis-clang $(DESTDIR)/bin/orbis-as
	ln -sf prospero-clang $(DESTDIR)/bin/prospero-as

	for F in clang clang++ pkg-config cmake meson deploy; do \
		install -m 755 bin/sce-$$F $(DESTDIR)/bin/orbis-$$F || exit 1; \
		install -m 755 bin/sce-$$F $(DESTDIR)/bin/prospero-$$F || exit 1; \
	done

	install -m 755 bin/sce-lld $(DESTDIR)/bin/orbis-ld
	install -m 755 bin/sce-lld $(DESTDIR)/bin/prospero-lld
	ln -sf prospero-lld $(DESTDIR)/bin/prospero-ld
