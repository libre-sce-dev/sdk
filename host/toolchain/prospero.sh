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

export SYSROOT="${LIBRE_SCE_SDK}/prospero"
export PREFIX="/user/local"

export CROSS_PREFIX=${LIBRE_SCE_SDK}/bin/prospero-

export AS=${LIBRE_SCE_SDK}/bin/prospero-as
export CC=${LIBRE_SCE_SDK}/bin/prospero-clang
export CXX=${LIBRE_SCE_SDK}/bin/prospero-clang++
export OBJC=${LIBRE_SCE_SDK}/bin/prospero-clang
export OBJCXX=${LIBRE_SCE_SDK}/bin/prospero-clang++
export LD=${LIBRE_SCE_SDK}/bin/prospero-lld

export AR=${LIBRE_SCE_SDK}/bin/prospero-ar
export NM=${LIBRE_SCE_SDK}/bin/prospero-nm
export OBJCOPY=${LIBRE_SCE_SDK}/bin/prospero-objcopy
export RANLIB=${LIBRE_SCE_SDK}/bin/prospero-ranlib
export STRIP=${LIBRE_SCE_SDK}/bin/prospero-strip

export MAKE="$(command -v gmake || echo make)"
export CMAKE=${LIBRE_SCE_SDK}/bin/prospero-cmake
export MESON=${LIBRE_SCE_SDK}/bin/prospero-meson
export PKG_CONFIG=${LIBRE_SCE_SDK}/bin/prospero-pkg-config

export ELF2SELF=${LIBRE_SCE_SDK}/bin/prospero-elf2self
export MKPARAM=${LIBRE_SCE_SDK}/bin/prospero-mkparam
export MKDDS=${LIBRE_SCE_SDK}/bin/prospero-mkdds
export MKGP5=${LIBRE_SCE_SDK}/bin/prospero-mkgp5
export MKPKG=${LIBRE_SCE_SDK}/bin/prospero-mkpkg
export DEPLOY=${LIBRE_SCE_SDK}/bin/prospero-deploy
