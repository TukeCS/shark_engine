#pragma once

#include <string>

namespace shark {

// 2D texture loaded from an image file (png, jpg etc)
class Texture {
public:
    Texture() = default;
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    // Path is relative to the assets folder, like "textures/checker.png"
    bool load(const std::string& path);

    void bind(unsigned int slot = 0) const;

private:
    unsigned int m_id = 0;
};

} // namespace shark
