#include "renderer/Shader.h"

#include "renderer/GL.h"
#include <glm/gtc/type_ptr.hpp>

#include <cstdio>
#include <fstream>
#include <sstream>

namespace shark {

namespace {

bool readFile(const std::string& relPath, std::string& out)
{
    const std::string path = std::string(SHARK_ASSET_DIR) + "/" + relPath;
    std::ifstream file(path);
    if (!file) {
        std::fprintf(stderr, "Could not open %s\n", path.c_str());
        return false;
    }
    std::stringstream ss;
    ss << file.rdbuf();
    out = ss.str();
    return true;
}

// Shader files have no #version, I add it here so they work on desktop GL 3.3 and WebGL2
#ifdef __EMSCRIPTEN__
constexpr const char* kShaderHeader = "#version 300 es\nprecision highp float;\n";
#else
constexpr const char* kShaderHeader = "#version 330 core\n";
#endif

GLuint compile(GLenum type, const std::string& src, const std::string& name)
{
    GLuint shader = glCreateShader(type);
    const char* texts[] = {kShaderHeader, src.c_str()};
    glShaderSource(shader, 2, texts, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Shader compile error in %s:\n%s\n", name.c_str(), log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

} // namespace

Shader::~Shader()
{
    if (m_program)
        glDeleteProgram(m_program);
}

bool Shader::load(const std::string& vertPath, const std::string& fragPath)
{
    std::string vertSrc, fragSrc;
    if (!readFile(vertPath, vertSrc) || !readFile(fragPath, fragSrc))
        return false;

    GLuint vs = compile(GL_VERTEX_SHADER, vertSrc, vertPath);
    GLuint fs = compile(GL_FRAGMENT_SHADER, fragSrc, fragPath);
    if (!vs || !fs) {
        glDeleteShader(vs);
        glDeleteShader(fs);
        return false;
    }

    m_program = glCreateProgram();
    glAttachShader(m_program, vs);
    glAttachShader(m_program, fs);
    glLinkProgram(m_program);
    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint ok = 0;
    glGetProgramiv(m_program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(m_program, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Shader link error:\n%s\n", log);
        glDeleteProgram(m_program);
        m_program = 0;
        return false;
    }
    return true;
}

void Shader::bind() const { glUseProgram(m_program); }

void Shader::setInt(const char* name, int value) const
{
    glUniform1i(glGetUniformLocation(m_program, name), value);
}

void Shader::setMat4(const char* name, const glm::mat4& value) const
{
    glUniformMatrix4fv(glGetUniformLocation(m_program, name), 1, GL_FALSE, glm::value_ptr(value));
}

} // namespace shark
