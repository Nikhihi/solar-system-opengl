#include "Mesh.h"
#include <glad/glad.h>
#include <glm/gtc/constants.hpp>
#include <cmath>

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices)
    : indexCount(static_cast<unsigned int>(indices.size())) {
    // 将数据存入成员变量，供 setupMesh 使用
    // 注意：这里先复制一份，setupMesh 中需要 vertices 和 indices
    std::vector<Vertex> verts = vertices;
    std::vector<unsigned int> inds = indices;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(verts.size() * sizeof(Vertex)),
                 verts.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(inds.size() * sizeof(unsigned int)),
                 inds.data(), GL_STATIC_DRAW);

    // 顶点属性
    // Position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    // Normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));
    // TexCoords
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));

    glBindVertexArray(0);
}

Mesh::~Mesh() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void Mesh::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indexCount), GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void Mesh::drawLines() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_LINES, static_cast<GLsizei>(indexCount), GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void Mesh::setupMesh() {
    // 实际初始化在构造函数中完成
}

// ---- 球体生成 (UV Sphere) ----
std::unique_ptr<Mesh> Mesh::createSphere(float radius, unsigned int sectors, unsigned int stacks) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    for (unsigned int y = 0; y <= stacks; ++y) {
        float phi = glm::pi<float>() * static_cast<float>(y) / static_cast<float>(stacks);
        for (unsigned int x = 0; x <= sectors; ++x) {
            float theta = 2.0f * glm::pi<float>() * static_cast<float>(x) / static_cast<float>(sectors);

            float px = radius * sinf(phi) * cosf(theta);
            float py = radius * cosf(phi);
            float pz = radius * sinf(phi) * sinf(theta);

            // 法线: 球心在原点，法线就是归一化的位置
            glm::vec3 normal = glm::normalize(glm::vec3(px, py, pz));

            // 纹理坐标：水平环绕，垂直从北极到南极
            float u = static_cast<float>(x) / static_cast<float>(sectors);
            float v = static_cast<float>(y) / static_cast<float>(stacks);

            vertices.push_back(Vertex{glm::vec3(px, py, pz), normal, glm::vec2(u, v)});
        }
    }

    // 索引
    for (unsigned int y = 0; y < stacks; ++y) {
        for (unsigned int x = 0; x < sectors; ++x) {
            unsigned int i0 = y * (sectors + 1) + x;
            unsigned int i1 = i0 + 1;
            unsigned int i2 = (y + 1) * (sectors + 1) + x;
            unsigned int i3 = i2 + 1;

            indices.push_back(i0);
            indices.push_back(i2);
            indices.push_back(i1);

            indices.push_back(i1);
            indices.push_back(i2);
            indices.push_back(i3);
        }
    }

    return std::make_unique<Mesh>(vertices, indices);
}

// ---- 环形生成 (XZ 平面) ----
std::unique_ptr<Mesh> Mesh::createRing(float innerRadius, float outerRadius, unsigned int sectors) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    // 每个扇区 4 个顶点：inner+outer × 2
    for (unsigned int i = 0; i <= sectors; ++i) {
        float angle = 2.0f * glm::pi<float>() * static_cast<float>(i) / static_cast<float>(sectors);
        float cosA = cosf(angle);
        float sinA = sinf(angle);

        // 纹理坐标 u = 环绕角度, v = 0(内圈) 或 1(外圈)
        float u = static_cast<float>(i) / static_cast<float>(sectors);

        // 内圈顶点
        vertices.push_back(Vertex{
            glm::vec3(innerRadius * cosA, 0.0f, innerRadius * sinA),
            glm::vec3(0.0f, 1.0f, 0.0f),
            glm::vec2(u, 0.0f)
        });

        // 外圈顶点
        vertices.push_back(Vertex{
            glm::vec3(outerRadius * cosA, 0.0f, outerRadius * sinA),
            glm::vec3(0.0f, 1.0f, 0.0f),
            glm::vec2(u, 1.0f)
        });
    }

    // 索引：每个扇区两个三角形
    for (unsigned int i = 0; i < sectors; ++i) {
        unsigned int inner0 = i * 2;
        unsigned int outer0 = i * 2 + 1;
        unsigned int inner1 = (i + 1) * 2;
        unsigned int outer1 = (i + 1) * 2 + 1;

        // 三角形 1
        indices.push_back(inner0);
        indices.push_back(inner1);
        indices.push_back(outer0);

        // 三角形 2
        indices.push_back(outer0);
        indices.push_back(inner1);
        indices.push_back(outer1);
    }

    return std::make_unique<Mesh>(vertices, indices);
}

// ---- 立方体生成 (天空盒) ----
std::unique_ptr<Mesh> Mesh::createCube() {
    Vertex v;
    v.Normal = glm::vec3(0.0f);
    v.TexCoords = glm::vec2(0.0f);

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    float faces[6][4][3] = {
        // 右 (+X)
        {{ 1,  1,  1}, { 1, -1,  1}, { 1, -1, -1}, { 1,  1, -1}},
        // 左 (-X)
        {{-1,  1, -1}, {-1, -1, -1}, {-1, -1,  1}, {-1,  1,  1}},
        // 上 (+Y)
        {{-1,  1, -1}, { 1,  1, -1}, { 1,  1,  1}, {-1,  1,  1}},
        // 下 (-Y)
        {{-1, -1,  1}, { 1, -1,  1}, { 1, -1, -1}, {-1, -1, -1}},
        // 前 (+Z)
        {{-1,  1,  1}, { 1,  1,  1}, { 1, -1,  1}, {-1, -1,  1}},
        // 后 (-Z)
        {{ 1,  1, -1}, {-1,  1, -1}, {-1, -1, -1}, { 1, -1, -1}}
    };

    for (int f = 0; f < 6; f++) {
        unsigned int base = static_cast<unsigned int>(vertices.size());
        for (int i = 0; i < 4; i++) {
            v.Position = glm::vec3(faces[f][i][0], faces[f][i][1], faces[f][i][2]);
            vertices.push_back(v);
        }
        indices.push_back(base + 0);
        indices.push_back(base + 1);
        indices.push_back(base + 2);
        indices.push_back(base + 0);
        indices.push_back(base + 2);
        indices.push_back(base + 3);
    }

    return std::make_unique<Mesh>(vertices, indices);
}

// ---- 圆形线框 (轨道线) ----
std::unique_ptr<Mesh> Mesh::createCircle(float radius, unsigned int segments) {
    Vertex v;
    v.Normal = glm::vec3(0.0f, 1.0f, 0.0f);
    v.TexCoords = glm::vec2(0.0f);

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    for (unsigned int i = 0; i < segments; ++i) {
        float angle = 2.0f * glm::pi<float>() * static_cast<float>(i) / static_cast<float>(segments);
        v.Position = glm::vec3(cosf(angle), 0.0f, sinf(angle)) * radius;
        vertices.push_back(v);
    }

    for (unsigned int i = 0; i < segments; ++i) {
        indices.push_back(i);
        indices.push_back((i + 1) % segments);
    }

    return std::make_unique<Mesh>(vertices, indices);
}
