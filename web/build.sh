#!/usr/bin/env bash
# Compiles the VM to WebAssembly and assembles the static demo site in web/dist.
# Needs emcc on PATH (https://emscripten.org). CI runs this for GitHub Pages.
set -euo pipefail
cd "$(dirname "$0")"
rm -rf dist && mkdir -p dist
emcc -O2 -Wall -Wextra -DNEON_NO_TRACE -I../include \
  ../src/chunk.c ../src/vm.c neon_web.c \
  -sMODULARIZE=1 -sEXPORT_NAME=NeonVM -sENVIRONMENT=web \
  -sEXPORTED_RUNTIME_METHODS=UTF8ToString -sALLOW_MEMORY_GROWTH=1 \
  -o dist/neon_vm.js
cp index.html app.js demo.css og.jpg dist/
echo "built web/dist"
