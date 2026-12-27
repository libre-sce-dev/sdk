#!/usr/bin/env bash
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

set -e

SCRIPTDIR="${BASH_SOURCE[0]}"
SCRIPTDIR="$(dirname "${SCRIPTDIR}")"

export DESTDIR=$(mktemp -d)
trap 'rm -rf -- "$DESTDIR"' EXIT

make clean install
export LIBRE_SCE_SDK=$DESTDIR

MAKE_SAMPLES=("hello_dynlib"
	      "hello_world"
	      "libc_test")

CMAKE_SAMPLES=("hello_cmake"
	      )

MESON_SAMPLES=("hello_meson"
	      )

# Makefile samples
for SAMPLE in "${MAKE_SAMPLES[@]}"; do
    make -C $LIBRE_SCE_SDK/samples/$SAMPLE clean all
done


# CMake samples
for SAMPLE in "${CMAKE_SAMPLES[@]}"; do
    $LIBRE_SCE_SDK/bin/orbis-cmake \
	-S $LIBRE_SCE_SDK/samples/$SAMPLE \
	-B $LIBRE_SCE_SDK/samples/$SAMPLE/build-ps4

    $LIBRE_SCE_SDK/bin/orbis-cmake \
	--build $LIBRE_SCE_SDK/samples/$SAMPLE/build-ps4

    $LIBRE_SCE_SDK/bin/prospero-cmake \
	-S $LIBRE_SCE_SDK/samples/$SAMPLE \
	-B $LIBRE_SCE_SDK/samples/$SAMPLE/build-ps5

    $LIBRE_SCE_SDK/bin/prospero-cmake \
	--build $LIBRE_SCE_SDK/samples/$SAMPLE/build-ps5
done


#
# Meson samples
#
for SAMPLE in "${MESON_SAMPLES[@]}"; do
    $LIBRE_SCE_SDK/bin/orbis-meson \
	setup $LIBRE_SCE_SDK/samples/$SAMPLE/build-ps4 \
	$LIBRE_SCE_SDK/samples/$SAMPLE

    $LIBRE_SCE_SDK/bin/orbis-meson \
	compile -C $LIBRE_SCE_SDK/samples/$SAMPLE/build-ps4

    $LIBRE_SCE_SDK/bin/prospero-meson \
	setup $LIBRE_SCE_SDK/samples/$SAMPLE/build-ps5 \
	$LIBRE_SCE_SDK/samples/$SAMPLE

    $LIBRE_SCE_SDK/bin/prospero-meson \
	compile -C $LIBRE_SCE_SDK/samples/$SAMPLE/build-ps5
done
