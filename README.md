# Shark Engine

A small C++23 engine built with GLFW and Dear ImGui.

## Build

```sh
cmake -S . -B build
cmake --build build -j
./build/shark_engine
```

Dependencies (GLFW, Dear ImGui, GLEW, GLM, stb) are fetched automatically from GitHub by CMake.

## Web

It also runs in the browser with Emscripten (WebGL2). With [emsdk](https://emscripten.org/docs/getting_started/downloads.html) installed:

```sh
source ~/emsdk/emsdk_env.sh
web/build.sh            # builds into build-web/ and copies it to ~/Projects/portfolio/demos/shark_engine
web/build.sh some/dir   # or copy it somewhere else
```

To try it locally, serve the output folder (`python -m http.server` inside it) and open it in the browser.
