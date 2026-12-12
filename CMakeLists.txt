cmake_minimum_required(VERSION 3.24)
project(shark_engine LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # for clangd / editors

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

include(cmake/Dependencies.cmake)

add_executable(shark_engine
    src/main.cpp
    src/core/App.cpp
    src/renderer/Shader.cpp
    src/renderer/Texture.cpp
    src/renderer/Mesh.cpp
)

target_include_directories(shark_engine PRIVATE src)
target_link_libraries(shark_engine PRIVATE glfw imgui libglew_static glm::glm stb)

# Shaders and textures load straight from the source tree, so the exe runs from any folder
target_compile_definitions(shark_engine PRIVATE SHARK_ASSET_DIR="${CMAKE_SOURCE_DIR}/assets")

if(MSVC)
    target_compile_options(shark_engine PRIVATE /W4)
else()
    target_compile_options(shark_engine PRIVATE -Wall -Wextra -Wpedantic)
endif()
