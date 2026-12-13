#include "renderer/Mesh.h"

#include "renderer/GL.h"

#include <cstddef>

namespace shark {

Mesh::~Mesh()
{
    if (m_ebo) glDeleteBuffers(1, &m_ebo);
    if (m_vbo) glDeleteBuffers(1, &m_vbo);
    if (m_vao) glDeleteVertexArrays(1, &m_vao);
}

void Mesh::upload(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices)
{
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);

    glBindVertexArray(m_vao);

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    // layout(location = 0) vec3 aPos
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, position)));
    // layout(location = 1) vec2 aUV
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, uv)));

    glBindVertexArray(0);
    m_indexCount = static_cast<int>(indices.size());
}

void Mesh::draw() const
{
    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void Mesh::makeCube()
{
    // 6 faces * 4 corners, counter-clockwise when you look at it from outside
    const std::vector<Vertex> v = {
        // front (+Z)
        {{-0.5f, -0.5f,  0.5f}, {0, 0}}, {{ 0.5f, -0.5f,  0.5f}, {1, 0}},
        {{ 0.5f,  0.5f,  0.5f}, {1, 1}}, {{-0.5f,  0.5f,  0.5f}, {0, 1}},
        // back (-Z)
        {{ 0.5f, -0.5f, -0.5f}, {0, 0}}, {{-0.5f, -0.5f, -0.5f}, {1, 0}},
        {{-0.5f,  0.5f, -0.5f}, {1, 1}}, {{ 0.5f,  0.5f, -0.5f}, {0, 1}},
        // left (-X)
        {{-0.5f, -0.5f, -0.5f}, {0, 0}}, {{-0.5f, -0.5f,  0.5f}, {1, 0}},
        {{-0.5f,  0.5f,  0.5f}, {1, 1}}, {{-0.5f,  0.5f, -0.5f}, {0, 1}},
        // right (+X)
        {{ 0.5f, -0.5f,  0.5f}, {0, 0}}, {{ 0.5f, -0.5f, -0.5f}, {1, 0}},
        {{ 0.5f,  0.5f, -0.5f}, {1, 1}}, {{ 0.5f,  0.5f,  0.5f}, {0, 1}},
        // top (+Y)
        {{-0.5f,  0.5f,  0.5f}, {0, 0}}, {{ 0.5f,  0.5f,  0.5f}, {1, 0}},
        {{ 0.5f,  0.5f, -0.5f}, {1, 1}}, {{-0.5f,  0.5f, -0.5f}, {0, 1}},
        // bottom (-Y)
        {{-0.5f, -0.5f, -0.5f}, {0, 0}}, {{ 0.5f, -0.5f, -0.5f}, {1, 0}},
        {{ 0.5f, -0.5f,  0.5f}, {1, 1}}, {{-0.5f, -0.5f,  0.5f}, {0, 1}},
    };

    std::vector<unsigned int> idx;
    for (unsigned int face = 0; face < 6; ++face) {
        const unsigned int b = face * 4;
        idx.insert(idx.end(), {b, b + 1, b + 2, b + 2, b + 3, b});
    }

    upload(v, idx);
}

} // namespace shark
