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

export PS5_HOMEBREW_SDK="$(realpath "$(dirname "${BASH_SOURCE[0]}")/..")"

export SYSROOT="${PS5_HOMEBREW_SDK}/target"
export PREFIX="/usr"

export AS=${PS5_HOMEBREW_SDK}/bin/prospero-as
export CC=${PS5_HOMEBREW_SDK}/bin/prospero-clang
export CXX=${PS5_HOMEBREW_SDK}/bin/prospero-clang++
export OBJC=${PS5_HOMEBREW_SDK}/bin/prospero-clang
export OBJCXX=${PS5_HOMEBREW_SDK}/bin/prospero-clang++
export LD=${PS5_HOMEBREW_SDK}/bin/prospero-lld

export AR=${PS5_HOMEBREW_SDK}/bin/prospero-ar
export NM=${PS5_HOMEBREW_SDK}/bin/prospero-nm
export OBJCOPY=${PS5_HOMEBREW_SDK}/bin/prospero-objcopy
export RANLIB=${PS5_HOMEBREW_SDK}/bin/prospero-ranlib
export STRIP=${PS5_HOMEBREW_SDK}/bin/prospero-strip

export MAKE="$(command -v gmake || echo make)"
export CMAKE=${PS5_HOMEBREW_SDK}/bin/prospero-cmake
export MESON=${PS5_HOMEBREW_SDK}/bin/prospero-meson
export PKG_CONFIG=${PS5_HOMEBREW_SDK}/bin/prospero-pkg-config

export ELF2SELF=${PS5_HOMEBREW_SDK}/bin/prospero-elf2self
export MKGP5=${PS5_HOMEBREW_SDK}/bin/prospero-mkgp5
export MKPKG=${PS5_HOMEBREW_SDK}/bin/prospero-mkpkg
export DEPLOY=${PS5_HOMEBREW_SDK}/bin/prospero-deploy
