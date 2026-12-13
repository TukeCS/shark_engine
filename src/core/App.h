#pragma once

#include <memory>

struct GLFWwindow;

namespace shark {

class Shader;
class Texture;
class Mesh;

class App {
public:
    App();
    ~App();

    App(const App&) = delete;
    App& operator=(const App&) = delete;

    int run();

private:
    bool init();
    void shutdown();
    void tick(); // one trip round the main loop
    void frame(float dt);
    void handleMouse();

    GLFWwindow* m_window = nullptr;
    double m_lastTime = 0.0;

    // GPU stuff, has to be freed in shutdown() before the GL context dies
    std::unique_ptr<Shader> m_shader;
    std::unique_ptr<Texture> m_texture;
    std::unique_ptr<Mesh> m_cube;

    // Cube rotation in radians, left drag changes it
    float m_yaw = 0.6f;
    float m_pitch = 0.4f;
    float m_dragSpeed = 0.01f; // radians per pixel

    bool m_autoSpin = true;
    float m_rotationSpeed = 0.8f; // radians per second when auto spin is on

    [[maybe_unused]] bool m_vsync = true; // unused on web, swap interval 1 caps fps at the monitor refresh rate

    bool m_dragging = false;
    double m_lastX = 0.0;
    double m_lastY = 0.0;

    // FPS counter, averaged over half a second so the number doesn't flicker
    float m_fps = 0.0f;
    float m_frameMs = 0.0f;
    float m_fpsTimer = 0.0f;
    int m_fpsFrames = 0;
};

} // namespace shark
