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

TOPDIR := $(patsubst %/,%,$(dir $(abspath $(lastword $(MAKEFILE_LIST)))))

MAKE   ?= gmake
PYTHON ?= python3

ifeq ($(PLATFORM),ps4-homebrew)
    CONSOLE := ps4
    TARGET := x86_64-scei-ps4
    PREFIX := orbis
    FREEBSD := freebsd-9.3
    DESTDIR ?= /opt/ps4-homebrew-sdk
else ifeq ($(PLATFORM),ps5-homebrew)
    CONSOLE := ps5
    TARGET := x86_64-sie-ps5
    PREFIX := prospero
    FREEBSD := freebsd-11.4
    DESTDIR ?= /opt/ps5-homebrew-sdk
else ifeq ($(PLATFORM),ps4-payload)
    CONSOLE := ps4
    TARGET := x86_64-scei-ps4
    PREFIX := orbis
    FREEBSD := freebsd-9.3
    DESTDIR ?= /opt/ps4-payload-sdk
else ifeq ($(PLATFORM),ps5-payload)
    CONSOLE := ps5
    TARGET := x86_64-sie-ps5
    PREFIX := prospero
    FREEBSD := freebsd-11.4
    DESTDIR ?= /opt/ps5-payload-sdk
else
    $(error Set PLATFORM to ps4-homebrew, ps5-homebrew, ps4-payload or ps5-payload)
endif

ifneq ($(words $(DESTDIR)),1)
    $(error Set DESTDIR to a folder without spaces in its path)
endif

# All folders install to the same place, also when the path is relative
override DESTDIR := $(if $(filter /%,$(DESTDIR)),$(DESTDIR),$(TOPDIR)/$(DESTDIR))

# The headers, with the preferred folder first
INCDIRS := $(wildcard $(addprefix $(TOPDIR)/include/,$(PLATFORM) $(CONSOLE) freebsd-13.1 $(FREEBSD)))

LLVM_CONFIG_CANDIDATES := llvm-config-23 llvm-config-22 llvm-config-21 \
                          llvm-config
LLVM_CONFIG_CANDIDATES := $(strip $(foreach LCC,$(LLVM_CONFIG_CANDIDATES), \
                          $(if $(shell command -v $(LCC) 2>/dev/null),$(LCC))))

LLVM_CONFIG ?= $(firstword $(LLVM_CONFIG_CANDIDATES))
ifeq ($(strip $(LLVM_CONFIG)),)
    $(error Unable to find llvm-config; set LLVM_CONFIG explicitly)
endif

LLVM_BINDIR := $(shell $(LLVM_CONFIG) --bindir)

CC  := $(LLVM_BINDIR)/clang
AR  := $(LLVM_BINDIR)/llvm-ar
LD  := $(LLVM_BINDIR)/ld.lld

# Object files of all platforms can be around at the same time
O := build/$(PLATFORM)
