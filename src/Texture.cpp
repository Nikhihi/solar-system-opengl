#include "Texture.h"
#include <glad/glad.h>
#include <fstream>
#include <vector>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

Texture::Texture(const char* path, bool alpha) : width(0), height(0), nrChannels(0) {
    glGenTextures(1, &ID);

    // 使用 std::ifstream 读取文件到内存（避免中文路径编码问题）
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cerr << "ERROR::TEXTURE::FILE_NOT_FOUND: " << path << std::endl;
        glDeleteTextures(1, &ID);
        return;
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    std::vector<unsigned char> buffer(static_cast<size_t>(size));
    if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        std::cerr << "ERROR::TEXTURE::FILE_READ_FAILED: " << path << std::endl;
        glDeleteTextures(1, &ID);
        return;
    }
    file.close();

    // 使用 stbi_load_from_memory 解码
    int desiredChannels = alpha ? 4 : 0;
    unsigned char* data = stbi_load_from_memory(
        buffer.data(), static_cast<int>(buffer.size()),
        &width, &height, &nrChannels, desiredChannels);

    if (data) {
        GLenum format = GL_RGB;
        if (nrChannels == 1)
            format = GL_RED;
        else if (nrChannels == 3)
            format = GL_RGB;
        else if (nrChannels == 4 || alpha)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, ID);
        glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(format), width, height,
                     0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
        std::cout << "TEXTURE loaded: " << path << " (" << width << "x" << height
                  << ", channels=" << nrChannels << ")" << std::endl;
    } else {
        std::cerr << "ERROR::TEXTURE::STBI_LOAD_FAILED: " << path << std::endl;
        glDeleteTextures(1, &ID);
    }
}

// 纯色回退纹理（用于缺失贴图的行星）
Texture::Texture(const glm::vec3& solidColor) : width(1), height(1), nrChannels(3) {
    glGenTextures(1, &ID);
    unsigned char data[3] = {
        static_cast<unsigned char>(solidColor.r * 255),
        static_cast<unsigned char>(solidColor.g * 255),
        static_cast<unsigned char>(solidColor.b * 255)
    };
    glBindTexture(GL_TEXTURE_2D, ID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

Texture::~Texture() {
    glDeleteTextures(1, &ID);
}

void Texture::bind(unsigned int slot) const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, ID);
}
