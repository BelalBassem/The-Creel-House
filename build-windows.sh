#!/bin/sh
# Windows build (Git Bash + MinGW gcc + Ninja + CMake). Same usage as build-macos.sh:
#   sh ./build-windows.sh               # build + run
#   sh ./build-windows.sh --build-only  # build only
# GLFW: set GLFW_DIR to the folder that contains lib/cmake/glfw3 (default: %USERPROFILE%/dev-libs/glfw).
set -eu
cd "$(dirname "$0")"

GLFW_DIR="${GLFW_DIR:-${USERPROFILE:-$HOME}/dev-libs/glfw}"
# Native CMake needs C:/... paths, not Git Bash /c/... paths.
command -v cygpath >/dev/null 2>&1 && GLFW_DIR="$(cygpath -m "$GLFW_DIR")"

cmake -S . -B build/win -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$GLFW_DIR"
cmake --build build/win --parallel
cp build/win/HauntedHouse.exe build/HauntedHouse.exe

if [ "${1:-}" = "--build-only" ]; then
    exit 0
fi

exec ./build/HauntedHouse.exe "$@"
