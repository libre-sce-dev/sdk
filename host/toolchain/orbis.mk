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

LIBRE_SCE_SDK := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))..)

CROSS_PREFIX := $(LIBRE_SCE_SDK)/bin/orbis-

AS         := $(LIBRE_SCE_SDK)/bin/orbis-clang
CC         := $(LIBRE_SCE_SDK)/bin/orbis-clang
CXX        := $(LIBRE_SCE_SDK)/bin/orbis-clang++
LD         := $(LIBRE_SCE_SDK)/bin/orbis-ld
PKG_CONFIG := $(LIBRE_SCE_SDK)/bin/orbis-pkg-config
AR         := $(LIBRE_SCE_SDK)/bin/orbis-ar
NM         := $(LIBRE_SCE_SDK)/bin/orbis-nm
OBJCOPY    := $(LIBRE_SCE_SDK)/bin/orbis-objcopy
RANLIB     := $(LIBRE_SCE_SDK)/bin/orbis-ranlib
STRIP      := $(LIBRE_SCE_SDK)/bin/orbis-strip

ELF2SELF   := $(LIBRE_SCE_SDK)/bin/orbis-elf2self
MKPARAM    := $(LIBRE_SCE_SDK)/bin/orbis-mkparam
MKGP4      := $(LIBRE_SCE_SDK)/bin/orbis-mkgp4
MKPKG      := $(LIBRE_SCE_SDK)/bin/orbis-mkpkg
DEPLOY     := $(LIBRE_SCE_SDK)/bin/orbis-deploy

SYSROOT    := $(LIBRE_SCE_SDK)/orbis
PREFIX     := /user/local
