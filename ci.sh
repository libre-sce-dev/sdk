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

TMP=$(mktemp -d)
trap 'rm -rf -- "$TMP"' EXIT

# Kept if it is set, e.g. by the workflow that uploads the SDK
export DESTDIR=${DESTDIR:-$TMP/sdk}

make clean install
export LIBRE_SCE_SDK=$DESTDIR

# Build in a copy, to keep what is built out of the SDK
SAMPLES=$TMP/samples
cp -r $LIBRE_SCE_SDK/samples $SAMPLES

MAKE_SAMPLES=("hello_dynlib"
	      "hello_static"
	      "hello_world"
	      "libc_sys_test"
	      "libc_test")

CMAKE_SAMPLES=("heap_test"
	       "hello_cmake"
	      )

MESON_SAMPLES=("hello_meson"
	      )

# Makefile samples
for SAMPLE in "${MAKE_SAMPLES[@]}"; do
    make -C $SAMPLES/$SAMPLE clean all
done


# CMake samples
for SAMPLE in "${CMAKE_SAMPLES[@]}"; do
    $LIBRE_SCE_SDK/bin/orbis-cmake \
	-S $SAMPLES/$SAMPLE \
	-B $SAMPLES/$SAMPLE/build-ps4

    $LIBRE_SCE_SDK/bin/orbis-cmake \
	--build $SAMPLES/$SAMPLE/build-ps4

    $LIBRE_SCE_SDK/bin/prospero-cmake \
	-S $SAMPLES/$SAMPLE \
	-B $SAMPLES/$SAMPLE/build-ps5

    $LIBRE_SCE_SDK/bin/prospero-cmake \
	--build $SAMPLES/$SAMPLE/build-ps5
done


#
# Meson samples
#
for SAMPLE in "${MESON_SAMPLES[@]}"; do
    $LIBRE_SCE_SDK/bin/orbis-meson \
	setup $SAMPLES/$SAMPLE/build-ps4 \
	$SAMPLES/$SAMPLE

    $LIBRE_SCE_SDK/bin/orbis-meson \
	compile -C $SAMPLES/$SAMPLE/build-ps4

    $LIBRE_SCE_SDK/bin/prospero-meson \
	setup $SAMPLES/$SAMPLE/build-ps5 \
	$SAMPLES/$SAMPLE

    $LIBRE_SCE_SDK/bin/prospero-meson \
	compile -C $SAMPLES/$SAMPLE/build-ps5
done
