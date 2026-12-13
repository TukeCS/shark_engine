#!/bin/sh
# Build shark_engine for the web and write it into the portfolio's demo folder
# Needs emsdk activated first: source ~/emsdk/emsdk_env.sh
set -e
cd "$(dirname "$0")/.."
DEMO="${1:-$HOME/Projects/portfolio/demos/shark_engine}"
emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release
cmake --build build-web -j
mkdir -p "$DEMO"
cp build-web/shark_engine.html "$DEMO/index.html"
cp build-web/shark_engine.js build-web/shark_engine.wasm build-web/shark_engine.data "$DEMO/"
echo "wrote $DEMO"
