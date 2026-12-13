# Shark Engine

A small C++23 engine built with GLFW and Dear ImGui.

## Build

```sh
cmake -S . -B build
cmake --build build -j
./build/shark_engine
```

Dependencies (GLFW, Dear ImGui, GLEW, GLM, stb) are fetched automatically from GitHub by CMake.
