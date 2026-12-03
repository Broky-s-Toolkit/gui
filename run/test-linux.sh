#!/bin/bash

# Builds and runs every tests/*.c program. Each test opens a real raylib
# window, drives the GUI with scripted input and exits with 1 on failure.

set -e

ROOT_DIR="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
cd "${ROOT_DIR}"

mkdir -p bin/tests-linux

RAYLIB_DIR="${RAYLIB_DIR:-${ROOT_DIR}/3rd/raylib}"
if [ -f "${RAYLIB_DIR}/src/raylib.h" ] && [ -f "${RAYLIB_DIR}/src/libraylib.so" ]; then
    RAYLIB_CFLAGS="-I${RAYLIB_DIR}/src"
    RAYLIB_LIBS="-L${RAYLIB_DIR}/src -Wl,-rpath,${RAYLIB_DIR}/src -lraylib"
elif pkg-config --exists raylib 2>/dev/null; then
    RAYLIB_CFLAGS="$(pkg-config --cflags raylib)"
    RAYLIB_PKG_LIBDIR="$(pkg-config --variable=libdir raylib)"
    RAYLIB_LIBS="$(pkg-config --libs raylib) -Wl,-rpath,${RAYLIB_PKG_LIBDIR}"
else
    echo "raylib no está disponible. Sigue docs/install/steamos.md." >&2
    exit 1
fi

# Raylib input functions replaced by tests/input.h
WRAP="-Wl,--wrap=GetMousePosition,--wrap=GetMouseWheelMove"
WRAP="${WRAP},--wrap=IsMouseButtonDown,--wrap=IsMouseButtonPressed"
WRAP="${WRAP},--wrap=GetCharPressed,--wrap=IsKeyPressed"

FAILED=0
for TEST in tests/*.c; do
    [ -e "${TEST}" ] || continue
    NAME="$(basename "${TEST}" .c)"
    gcc -Wall -Wextra -Wno-unused-function -Wno-unused-value \
        "${TEST}" -g -o "bin/tests-linux/${NAME}" -std=c17 -pedantic \
        ${RAYLIB_CFLAGS} -Isrc -I. ${RAYLIB_LIBS} ${WRAP} -lm -pthread
    echo "== ${NAME}"
    "./bin/tests-linux/${NAME}" || FAILED=1
done

if [ "${FAILED}" -ne 0 ]; then
    echo "Some tests failed." >&2
    exit 1
fi
echo "All tests passed."
