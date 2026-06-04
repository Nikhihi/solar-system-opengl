#pragma once

#include <glm/glm.hpp>
#include <string>

class Texture {
public:
    unsigned int ID;

    Texture(const char* path, bool alpha = false);
    Texture(const glm::vec3& solidColor);  // 纯色回退纹理
    ~Texture();

    void bind(unsigned int slot = 0) const;

private:
    int width, height, nrChannels;
};
