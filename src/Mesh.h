#pragma once

#include <glm/glm.hpp>
#include <vector>
#include <memory>

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

class Mesh {
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    ~Mesh();

    void draw() const;
    void drawLines() const;  // GL_LINES 模式绘制

    // 静态工厂方法
    static std::unique_ptr<Mesh> createSphere(float radius, unsigned int sectors, unsigned int stacks);
    static std::unique_ptr<Mesh> createRing(float innerRadius, float outerRadius, unsigned int sectors);
    static std::unique_ptr<Mesh> createCube();
    static std::unique_ptr<Mesh> createCircle(float radius, unsigned int segments);

private:
    void setupMesh();

    unsigned int VAO, VBO, EBO;
    unsigned int indexCount;
};
