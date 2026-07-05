#!/usr/bin/env bash
# Build and run one homework's GoogleTest suite with plain g++ (MSYS2 UCRT64).
#
# Usage:  bash scripts/build_hw.sh HW1        # build + run HW1 tests
#         bash scripts/build_hw.sh HW2 build  # build only
#
# Requires third_party/lib/libgtest.a + libgmock.a (run scripts/get_gtest.sh first).
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
HW="${1:?usage: build_hw.sh HWn}"
MODE="${2:-run}"
DIR="$ROOT/$HW"
TP="$ROOT/third_party"

[ -d "$DIR" ] || { echo "no such homework: $HW"; exit 1; }
[ -f "$TP/lib/libgtest.a" ] || { echo "gtest not built; run scripts/get_gtest.sh"; exit 1; }

# Collect the homework's own translation units (everything in src/).
SRCS=()
for f in "$DIR"/src/*.cpp; do SRCS+=("$f"); done

STD=17
EXTRA_LIBS=()
DEFS=()
case "$HW" in
  HW2)  STD=20
        # OpenSSL, plus the Win32 system libs its STATIC archives depend on
        # (needed because we link -static to dodge the ld iostream/EH crash).
        EXTRA_LIBS+=(-lssl -lcrypto -lws2_32 -lcrypt32 -lgdi32 -luser32 -ladvapi32)
        # The course crypto.cpp uses OpenSSL's low-level RSA/SHA APIs, deprecated
        # (but still present) in OpenSSL 3.x. Silence the deprecation warnings.
        DEFS+=(-DOPENSSL_SUPPRESS_DEPRECATED) ;;
  HW6)  STD=20 ;;
esac

BUILD="$DIR/build"
mkdir -p "$BUILD"
OUT="$BUILD/main.exe"

echo ">> building $HW (c++$STD) ..."
# NOTE: -static is REQUIRED on this MSYS2 UCRT64 box: its binutils 2.43.1 ld.exe
# segfaults when producing a dynamically-linked exe that pulls in libstdc++'s
# iostream/exception machinery (which every gtest binary does). Static linking
# bypasses the crashing DLL-import codepath. See scripts/get_gtest.sh / README.
# NOTE: -O0 (not -O2). HW4's unit tests deliberately call an explicit destructor
# (ptr1.~SharedPtr()) and then read the object; at -O2 the optimizer treats the
# destructed object as dead and keeps a stale pointer cached, breaking the read.
# The course's own CMake build is unoptimized, so we match it.
g++ -std=c++$STD -O0 -static "${DEFS[@]}" \
    -I"$DIR/include" \
    -isystem "$TP/include" \
    "${SRCS[@]}" \
    -L"$TP/lib" -lgtest -lgmock \
    "${EXTRA_LIBS[@]}" -pthread \
    -o "$OUT"

echo ">> built: $OUT"
[ "$MODE" = build ] && exit 0

# Some homeworks (HW6) read data files by bare name from the working directory.
# The course CMake copies resources/* next to the binary (configure_file COPYONLY),
# so mirror that: stage the resources into build/ and run the exe from there.
echo ">> running $HW tests ..."
if [ -d "$DIR/resources" ]; then
  cp -f "$DIR"/resources/*.txt "$DIR"/resources/*.csv "$BUILD/" 2>/dev/null || true
fi
cd "$BUILD"
"./main.exe"
