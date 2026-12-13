include(FetchContent)

# GLM still asks for an ancient cmake version so I bump it here to stop the deprecation spam
set(CMAKE_POLICY_VERSION_MINIMUM 3.10)

# ---- GLFW ----
if(EMSCRIPTEN)
    # Emscripten has its own glfw port (pongasoft/emscripten-glfw) so I don't fetch it for web
    add_library(glfw INTERFACE)
    target_compile_options(glfw INTERFACE --use-port=contrib.glfw3)
    target_link_options(glfw INTERFACE --use-port=contrib.glfw3)
else()
    set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.5.1
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(glfw)
endif()

# ---- Dear ImGui (docking branch) ----
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.93.1-docking
    GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(imgui)

# Imgui has no CMakeLists so I build it myself

add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)
target_link_libraries(imgui PUBLIC glfw)
if(NOT EMSCRIPTEN)
    find_package(OpenGL REQUIRED)
    target_link_libraries(imgui PUBLIC OpenGL::GL)
endif()

# ---- GLEW ----
# Loads the OpenGL functions, glew-cmake already has the generated sources
# (not needed for web, WebGL functions are just there)
if(NOT EMSCRIPTEN)
    set(ONLY_LIBS                ON  CACHE BOOL "" FORCE)
    set(glew-cmake_BUILD_SHARED  OFF CACHE BOOL "" FORCE)
    set(glew-cmake_BUILD_STATIC  ON  CACHE BOOL "" FORCE)

    FetchContent_Declare(glew
        GIT_REPOSITORY https://github.com/Perlmint/glew-cmake.git
        GIT_TAG        glew-cmake-2.3.1
        GIT_SHALLOW    TRUE
        EXCLUDE_FROM_ALL # I never install glew, this drops its broken install rules
    )
    FetchContent_MakeAvailable(glew)
endif()

# ---- GLM ----
# Vector / matrix maths
FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.1
    GIT_SHALLOW    TRUE
    SYSTEM # its headers warn under clang (emscripten), not my problem
)

# ---- stb ----
# stb_image for loading textures, header only so I pinned a commit
FetchContent_Declare(stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG        21866938dc8288aec83f31bb02e655a0d3847cd7
)

FetchContent_MakeAvailable(glm stb)

add_library(stb INTERFACE)
target_include_directories(stb SYSTEM INTERFACE ${stb_SOURCE_DIR})
