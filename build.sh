#!/bin/bash
# bash build.sh        -> build/vascolet2.exe
# bash build.sh demo   -> build/engine_demo.exe (only the engine and tests/engine_demo.cpp)
# bash build.sh test   -> builds and runs the engine's checks
# Compiler: 32-bit MinGW g++ (w64devkit x86) on the PATH, or set W64DEVKIT to its bin folder.
cd "$(dirname "$0")" || exit 1
[ -n "$W64DEVKIT" ] && export PATH="$W64DEVKIT:$PATH"
mkdir -p build
exec make --no-print-directory -k -j2 "${1:-game}"
