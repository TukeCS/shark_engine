#pragma once

#include <glm/glm.hpp>

#include <vector>

namespace shark {

struct Vertex {
    glm::vec3 position;
    glm::vec2 uv;
};

// Vertices + indices living on the GPU (VAO / VBO / EBO)
class Mesh {
public:
    Mesh() = default;
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void upload(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    void draw() const;

    // 1x1x1 cube centred on the origin.
    // Every face has its own 4 vertices so each one gets the whole texture
    void makeCube();

private:
    unsigned int m_vao = 0;
    unsigned int m_vbo = 0;
    unsigned int m_ebo = 0;
    int m_indexCount = 0;
};

} // namespace shark
