cmake_minimum_required(VERSION 3.25) # 3.25 for FetchContent SYSTEM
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
target_link_libraries(shark_engine PRIVATE glfw imgui glm::glm stb)

if(EMSCRIPTEN)
    # Web build: shark_engine.html/.js/.wasm/.data, assets get packed into the .data file
    set_target_properties(shark_engine PROPERTIES SUFFIX ".html")
    target_compile_definitions(shark_engine PRIVATE SHARK_ASSET_DIR="/assets")
    target_link_options(shark_engine PRIVATE
        -sMIN_WEBGL_VERSION=2
        -sMAX_WEBGL_VERSION=2
        -sALLOW_MEMORY_GROWTH=1
        --preload-file ${CMAKE_SOURCE_DIR}/assets@/assets
        --shell-file ${CMAKE_SOURCE_DIR}/web/shell.html
    )
    # Relink when the assets or the page change, otherwise the .data file goes stale
    file(GLOB_RECURSE SHARK_ASSETS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/assets/*)
    set_property(TARGET shark_engine APPEND PROPERTY LINK_DEPENDS
        ${CMAKE_SOURCE_DIR}/web/shell.html ${SHARK_ASSETS})
else()
    target_link_libraries(shark_engine PRIVATE libglew_static)
    # Shaders and textures load straight from the source tree, so the exe runs from any folder
    target_compile_definitions(shark_engine PRIVATE SHARK_ASSET_DIR="${CMAKE_SOURCE_DIR}/assets")
endif()

if(MSVC)
    target_compile_options(shark_engine PRIVATE /W4)
else()
    target_compile_options(shark_engine PRIVATE -Wall -Wextra -Wpedantic)
endif()
