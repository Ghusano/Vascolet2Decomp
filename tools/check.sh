#!/bin/bash
# Syntax/type check for one or more source files:  bash tools/check.sh src/engine/App.cpp
R="$(cd "$(dirname "$0")/.." && pwd)"; [ -n "$W64DEVKIT" ] && export PATH="$W64DEVKIT:$PATH"
for f in "$@"; do g++ -std=c++17 -fsyntax-only -msse2 -mfpmath=sse -Wall -DUNICODE -D_UNICODE -I"$R/src" "$f" && echo "ok $f"; done
