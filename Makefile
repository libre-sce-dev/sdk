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

# One of ps4-homebrew, ps5-homebrew, ps4-payload and ps5-payload
export PLATFORM ?= ps5-homebrew

TOPTARGETS := all clean install
SUBDIRS    := crt stubs libc include host

.PHONY: $(TOPTARGETS) $(SUBDIRS)

$(TOPTARGETS): $(SUBDIRS)

# one goal at a time, so that "make -j clean install" works
$(SUBDIRS):
	set -e; for G in $(or $(filter $(TOPTARGETS),$(MAKECMDGOALS)),all); do \
		$(MAKE) -C $@ $$G; \
	done

ifneq ($(filter-out clean,$(or $(MAKECMDGOALS),all)),)
include Makefile.inc

LLVM_MAJOR := $(firstword $(subst ., ,$(shell $(LLVM_CONFIG) --version)))
ifeq ($(shell test "$(LLVM_MAJOR)" -lt 21 && echo old),old)
$(warning $(LLVM_CONFIG) is of LLVM $(LLVM_MAJOR), but the SDK needs version 21 or later)
endif

install:
	install -d $(DESTDIR)/samples
	cp -r samples/$(PLATFORM)/. $(DESTDIR)/samples/
endif
