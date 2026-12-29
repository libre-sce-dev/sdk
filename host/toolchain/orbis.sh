#!/usr/bin/env bash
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

export LIBRE_SCE_SDK="$(realpath "$(dirname "${BASH_SOURCE[0]}")/..")"

export SYSROOT="${LIBRE_SCE_SDK}/orbis"
export PREFIX="/user/local"

export CROSS_PREFIX=${LIBRE_SCE_SDK}/bin/orbis-

export AS=${LIBRE_SCE_SDK}/bin/orbis-as
export CC=${LIBRE_SCE_SDK}/bin/orbis-clang
export CXX=${LIBRE_SCE_SDK}/bin/orbis-clang++
export OBJC=${LIBRE_SCE_SDK}/bin/orbis-clang
export OBJCXX=${LIBRE_SCE_SDK}/bin/orbis-clang++
export LD=${LIBRE_SCE_SDK}/bin/orbis-ld

export AR=${LIBRE_SCE_SDK}/bin/orbis-ar
export NM=${LIBRE_SCE_SDK}/bin/orbis-nm
export OBJCOPY=${LIBRE_SCE_SDK}/bin/orbis-objcopy
export RANLIB=${LIBRE_SCE_SDK}/bin/orbis-ranlib
export STRIP=${LIBRE_SCE_SDK}/bin/orbis-strip

export MAKE="$(command -v gmake || echo make)"
export CMAKE=${LIBRE_SCE_SDK}/bin/orbis-cmake
export MESON=${LIBRE_SCE_SDK}/bin/orbis-meson
export PKG_CONFIG=${LIBRE_SCE_SDK}/bin/orbis-pkg-config

export ELF2SELF=${LIBRE_SCE_SDK}/bin/orbis-elf2self
export MKPARAM=${LIBRE_SCE_SDK}/bin/orbis-mkparam
export MKGP4=${LIBRE_SCE_SDK}/bin/orbis-mkgp4
export MKPKG=${LIBRE_SCE_SDK}/bin/orbis-mkpkg
export DEPLOY=${LIBRE_SCE_SDK}/bin/orbis-deploy
