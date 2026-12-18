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

.PHONY: all clean install

all:

clean:

install:
	install -d $(DESTDIR)/bin
	install -d $(DESTDIR)/toolchain
	install -d $(DESTDIR)/target/lib

	install -m 755 $(PLATFORM)/bin/*        $(DESTDIR)/bin
	install -m 644 $(PLATFORM)/toolchain/*  $(DESTDIR)/toolchain
	install -m 644 $(PLATFORM)/ldscripts/*  $(DESTDIR)/target/lib

	for F in llvm-ar llvm-nm llvm-objcopy llvm-ranlib llvm-strip \
	         clang clang++ clang-cpp ld.lld; do \
		ln -sf $(PREFIX)-llvm $(DESTDIR)/bin/$$F || exit 1; \
	done
	for F in ar nm objcopy ranlib strip; do \
		ln -sf llvm-$$F $(DESTDIR)/bin/$(PREFIX)-$$F || exit 1; \
	done
	for F in as clang++; do \
		ln -sf $(PREFIX)-clang $(DESTDIR)/bin/$(PREFIX)-$$F || exit 1; \
	done
