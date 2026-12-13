#include "core/App.h"

#include "renderer/Mesh.h"
#include "renderer/Shader.h"
#include "renderer/Texture.h"

// GL.h (glew on desktop) must come before GLFW, it replaces the system gl.h
#include "renderer/GL.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <cstdio>

#ifdef __EMSCRIPTEN__
#include <GLFW/emscripten_glfw3.h>
#include <emscripten/emscripten.h>

// The page asks this before letting the wheel through, so it scrolls the website
// unless the mouse is over an imgui window
extern "C" EMSCRIPTEN_KEEPALIVE int shark_ui_wants_mouse()
{
    return ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse;
}
#endif

namespace shark {

App::App() = default;
App::~App() { shutdown(); }

int App::run()
{
    if (!init())
        return 1;

    m_lastTime = glfwGetTime();
#ifdef __EMSCRIPTEN__
    // Browser owns the loop and calls tick every frame, this never returns
    emscripten_set_main_loop_arg([](void* app) { static_cast<App*>(app)->tick(); }, this, 0, true);
#else
    while (!glfwWindowShouldClose(m_window))
        tick();
#endif
    return 0;
}

void App::tick()
{
    glfwPollEvents();

    // Time since last frame, so spinning and the fps counter don't depend on vsync
    const double now = glfwGetTime();
    const float dt = static_cast<float>(now - m_lastTime);
    m_lastTime = now;

    frame(dt);
#ifndef __EMSCRIPTEN__
    glfwSwapBuffers(m_window); // the browser presents the frame by itself
#endif
}

bool App::init()
{
    glfwSetErrorCallback([](int code, const char* desc) {
        std::fprintf(stderr, "GLFW error %d: %s\n", code, desc);
    });

    if (!glfwInit())
        return false;

#ifndef __EMSCRIPTEN__
    // Browser gives WebGL2 whatever I ask for so these are desktop only
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#endif

    m_window = glfwCreateWindow(1280, 720, "Shark Engine", nullptr, nullptr);
    if (!m_window)
        return false;

    glfwMakeContextCurrent(m_window);

#ifdef __EMSCRIPTEN__
    // Canvas follows the browser window size
    emscripten_glfw_make_canvas_resizable(m_window, "window", nullptr);
#else
    glfwSwapInterval(m_vsync ? 1 : 0);

    // Load the OpenGL functions. glewContextInit instead of glewInit because
    // glewInit also sets up GLX stuff, which fails on Wayland (glfw uses EGL there)
    if (glewContextInit() != GLEW_OK) {
        std::fprintf(stderr, "Failed to load OpenGL functions\n");
        return false;
    }
#endif

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

#ifdef __EMSCRIPTEN__
    // No imgui.ini in the browser
    io.IniFilename = nullptr;
    // Browser already handles devicePixelRatio, scaling again makes it huge
    const float dpiScale = 1.0f;
#else
    // Scale the UI for HiDPI / fractional scaling screens
    const float dpiScale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
#endif
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(dpiScale);
    style.FontScaleDpi = dpiScale;

    // Load the default font myself, otherwise imgui guesses and asserts
    // if the display scale changes between the first and second frame
    io.Fonts->AddFontDefaultVector();

    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
#ifdef __EMSCRIPTEN__
    ImGui_ImplOpenGL3_Init("#version 300 es");
#else
    ImGui_ImplOpenGL3_Init("#version 330");
#endif

    m_shader = std::make_unique<Shader>();
    if (!m_shader->load("shaders/cube.vert", "shaders/cube.frag"))
        return false;

    m_texture = std::make_unique<Texture>();
    if (!m_texture->load("textures/checker.png"))
        return false;

    m_cube = std::make_unique<Mesh>();
    m_cube->makeCube();

    return true;
}

void App::handleMouse()
{
    double x = 0.0, y = 0.0;
    glfwGetCursorPos(m_window, &x, &y);

    const bool down = glfwGetMouseButton(m_window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    // Only start a drag if the click wasn't on an imgui window,
    // but keep dragging even if the mouse goes over one
    if (down && !m_dragging && !ImGui::GetIO().WantCaptureMouse) {
        m_dragging = true;
        m_lastX = x;
        m_lastY = y;
    }
    if (!down)
        m_dragging = false;

    if (m_dragging) {
        // Drag right -> cube turns right, drag down -> top tips towards you
        m_yaw += static_cast<float>(x - m_lastX) * m_dragSpeed;
        m_pitch += static_cast<float>(y - m_lastY) * m_dragSpeed;
        m_lastX = x;
        m_lastY = y;
    }
}

void App::frame(float dt)
{
    // Count frames for half a second then work out the average
    m_fpsFrames++;
    m_fpsTimer += dt;
    if (m_fpsTimer >= 0.5f) {
        m_fps = m_fpsFrames / m_fpsTimer;
        m_frameMs = 1000.0f * m_fpsTimer / m_fpsFrames;
        m_fpsFrames = 0;
        m_fpsTimer = 0.0f;
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    handleMouse();

    // Auto spin pauses while I'm dragging so it doesn't fight the mouse
    if (m_autoSpin && !m_dragging)
        m_yaw += m_rotationSpeed * dt;

    // First time only, imgui's auto size squashes the sliders and cuts off their labels
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetFontSize() * 20.0f, 0.0f), ImGuiCond_FirstUseEver);
    ImGui::Begin("Cube");
    ImGui::Text("FPS: %.0f (%.2f ms)", m_fps, m_frameMs);
#ifndef __EMSCRIPTEN__
    // Off lets it run as fast as it can, but the compositor might still cap it
    // (no checkbox in the browser, it always syncs to the display)
    if (ImGui::Checkbox("VSync", &m_vsync))
        glfwSwapInterval(m_vsync ? 1 : 0);
#endif
    ImGui::Separator();
    ImGui::TextDisabled("Left drag to rotate");
    ImGui::Checkbox("Auto spin", &m_autoSpin);
    ImGui::SliderFloat("Spin speed", &m_rotationSpeed, 0.0f, 5.0f);
    ImGui::SliderFloat("Drag speed", &m_dragSpeed, 0.001f, 0.05f);
    if (ImGui::Button("Reset rotation")) {
        m_yaw = 0.6f;
        m_pitch = 0.4f;
    }
    ImGui::End();

    ImGui::Render();
    int w = 0, h = 0;
    glfwGetFramebufferSize(m_window, &w, &h);
    glViewport(0, 0, w, h);
    glClearColor(0.10f, 0.11f, 0.13f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Framebuffer is 0x0 when the window is minimised, skip drawing then
    if (w > 0 && h > 0) {
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);

        // model: pitch around X then yaw around Y, so dragging sideways
        // always spins around the screen's up axis
        glm::mat4 model = glm::rotate(glm::mat4(1.0f), m_pitch, glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, m_yaw, glm::vec3(0.0f, 1.0f, 0.0f));
        // view: camera sits 3 units back looking at the origin
        glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        // proj: 60 degree fov, aspect from the framebuffer
        glm::mat4 proj = glm::perspective(glm::radians(60.0f), float(w) / float(h), 0.1f, 100.0f);

        m_shader->bind();
        m_shader->setMat4("uModel", model);
        m_shader->setMat4("uView", view);
        m_shader->setMat4("uProjection", proj);
        m_shader->setInt("uTexture", 0);
        m_texture->bind(0);
        m_cube->draw();

        // Imgui sets its own state but turn these off anyway just in case
        glDisable(GL_CULL_FACE);
        glDisable(GL_DEPTH_TEST);
    }

    // Imgui last so it sits on top of the cube
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void App::shutdown()
{
    // Free the GPU stuff before the window (and the GL context with it) goes away
    m_cube.reset();
    m_texture.reset();
    m_shader.reset();

    if (ImGui::GetCurrentContext()) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }
    if (m_window) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }
    glfwTerminate();
}

} // namespace shark
