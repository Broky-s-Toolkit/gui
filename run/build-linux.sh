#!/bin/sh

set -eu

ROOT_DIR="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
cd "$ROOT_DIR"

mkdir -p bin/dbg-linux

if pkg-config --exists raylib 2>/dev/null; then
    RAYLIB_CFLAGS="$(pkg-config --cflags raylib)"
    RAYLIB_LIBDIR="$(pkg-config --variable=libdir raylib)"
    RAYLIB_LIBS="$(pkg-config --libs raylib) -Wl,-rpath,${RAYLIB_LIBDIR}"
elif [ -n "${RAYLIB_DIR:-}" ] && [ -f "${RAYLIB_DIR}/src/raylib.h" ]; then
    RAYLIB_CFLAGS="-I${RAYLIB_DIR}/src"
    RAYLIB_LIBS="-L${RAYLIB_DIR}/src -Wl,-rpath,${RAYLIB_DIR}/src -lraylib"
else
    echo "raylib is unavailable; install its pkg-config package or set RAYLIB_DIR." >&2
    exit 1
fi

CFLAGS="-std=c99 -pedantic -Wall -Wextra -Wno-unused-function -I. ${RAYLIB_CFLAGS}"

# shellcheck disable=SC2086
cc $CFLAGS -c tests/implementation.c -o bin/dbg-linux/implementation.o
# shellcheck disable=SC2086
cc $CFLAGS -c tests/declaration.c -o bin/dbg-linux/declaration.o
# shellcheck disable=SC2086
cc $CFLAGS examples/smoke.c -o bin/dbg-linux/gui-smoke ${RAYLIB_LIBS} -lm
