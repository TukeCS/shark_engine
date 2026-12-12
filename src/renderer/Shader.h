#pragma once

#include <glm/glm.hpp>

#include <string>

namespace shark {

// Vertex + fragment shader linked into one program
class Shader {
public:
    Shader() = default;
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    // Paths are relative to the assets folder, like "shaders/cube.vert"
    bool load(const std::string& vertPath, const std::string& fragPath);

    void bind() const;

    void setInt(const char* name, int value) const;
    void setMat4(const char* name, const glm::mat4& value) const;

private:
    unsigned int m_program = 0;
};

} // namespace shark
