#!/bin/sh
# Builds the browser demo into dist/. Needs Emscripten (https://emscripten.org).
set -e
cd "$(dirname "$0")/.."

rm -rf dist
mkdir dist
cp web/index.html web/style.css web/terminal.js dist/

emcc src/main.c web/web-input.c -o dist/app.js -O2 \
  -sASYNCIFY -sEXIT_RUNTIME -sMODULARIZE -sEXPORT_ES6 -sENVIRONMENT=web \
  -sINCOMING_MODULE_JS_API=stdout,onExit,locateFile \
  -Wl,--wrap=fgets -Wl,--wrap=getchar \
  --embed-file data@/data
