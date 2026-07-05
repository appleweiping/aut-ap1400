#!/usr/bin/env bash
# Fetch GoogleTest release-1.12.1 (the version the AP1400-2 course specifies) and
# build static libgtest.a / libgmock.a with plain g++ (no CMake required).
#
# Output layout (consumed by scripts/build_hw.sh):
#   third_party/include/gtest/*   third_party/include/gmock/*
#   third_party/lib/libgtest.a    third_party/lib/libgmock.a
#
# Usage:  bash scripts/get_gtest.sh
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TP="$ROOT/third_party"
SRC="$TP/googletest"
TAG="release-1.12.1"

mkdir -p "$TP/include" "$TP/lib"

if [ ! -d "$SRC" ]; then
  echo ">> cloning googletest $TAG ..."
  git clone --depth 1 --branch "$TAG" https://github.com/google/googletest.git "$SRC"
fi

GT="$SRC/googletest"
GM="$SRC/googlemock"

echo ">> compiling gtest-all.cc ..."
g++ -std=c++17 -isystem "$GT/include" -I"$GT" -isystem "$GM/include" -I"$GM" \
    -pthread -c "$GT/src/gtest-all.cc" -o "$TP/lib/gtest-all.o"
echo ">> compiling gmock-all.cc ..."
g++ -std=c++17 -isystem "$GT/include" -I"$GT" -isystem "$GM/include" -I"$GM" \
    -pthread -c "$GM/src/gmock-all.cc" -o "$TP/lib/gmock-all.o"

ar rcs "$TP/lib/libgtest.a" "$TP/lib/gtest-all.o"
ar rcs "$TP/lib/libgmock.a" "$TP/lib/gmock-all.o"
rm -f "$TP/lib/gtest-all.o" "$TP/lib/gmock-all.o"

cp -r "$GT/include/gtest" "$TP/include/"
cp -r "$GM/include/gmock" "$TP/include/"

echo ">> done. libs in third_party/lib, headers in third_party/include"
