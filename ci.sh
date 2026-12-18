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

# Builds an SDK and its samples: ./ci.sh ps4-homebrew|ps5-homebrew|ps4-payload|ps5-payload

set -e
cd "$(dirname "${BASH_SOURCE[0]}")"

TMP=$(mktemp -d)
trap 'rm -rf -- "$TMP"' EXIT
export DESTDIR=${DESTDIR:-$TMP/sdk}

PLATFORM=$1
case "$PLATFORM" in
    ps4-homebrew)
	export PS4_HOMEBREW_SDK=$DESTDIR
	TOOLCHAIN=orbis.sh;;
    ps5-homebrew)
	export PS5_HOMEBREW_SDK=$DESTDIR
	TOOLCHAIN=prospero.sh;;
    ps4-payload)
	export PS4_PAYLOAD_SDK=$DESTDIR
	TOOLCHAIN=orbis.sh;;
    ps5-payload)
	export PS5_PAYLOAD_SDK=$DESTDIR
	TOOLCHAIN=prospero.sh;;
    *)
	echo "Usage: $0 ps4-homebrew|ps5-homebrew|ps4-payload|ps5-payload" >&2
	exit 1;;
esac

make PLATFORM="$PLATFORM" clean
make PLATFORM="$PLATFORM" install

source "$DESTDIR/toolchain/$TOOLCHAIN"

cp -r "samples/$PLATFORM" "$TMP/samples"
CMAKE_CONFIG_ARGS=()
CMAKE_BUILD_ARGS=()
if [[ "$PLATFORM" = *-payload ]]; then # c++ payloads need libcxx, from pacbrew
    rm -r "$TMP"/samples/hello_cxx*
    CMAKE_CONFIG_ARGS=(-DCMAKE_CXX_COMPILER_WORKS=ON)
    CMAKE_BUILD_ARGS=(--target hello_c)
fi

for SAMPLE in "$TMP"/samples/*/; do
    if [ -e "$SAMPLE/CMakeLists.txt" ]; then
	$CMAKE -S "$SAMPLE" -B "$SAMPLE/build" "${CMAKE_CONFIG_ARGS[@]}"
	$CMAKE --build "$SAMPLE/build" "${CMAKE_BUILD_ARGS[@]}"
    elif [ -e "$SAMPLE/meson.build" ]; then
	$MESON setup "$SAMPLE" "$SAMPLE/build"
	$MESON compile -C "$SAMPLE/build"
    else
	$MAKE -C "$SAMPLE" clean all
    fi
done
