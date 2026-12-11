#pragma once

struct GLFWwindow;

namespace shark {

class App {
public:
    App() = default;
    ~App();

    App(const App&) = delete;
    App& operator=(const App&) = delete;

    int run();

private:
    bool init();
    void shutdown();
    void frame();

    GLFWwindow* m_window = nullptr;
};

} // namespace shark
