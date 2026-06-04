#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include <vector>
#include <string>

class Mesh;
class Texture;

class CelestialBody {
public:
    CelestialBody(
        std::shared_ptr<Mesh> mesh,
        std::shared_ptr<Texture> texture,
        float size,
        float orbitRadius,
        float orbitPeriod,
        float rotationPeriod,
        float orbitInclination,
        bool isEmissive = false,
        CelestialBody* parent = nullptr,
        bool useFallbackColor = false,
        glm::vec3 fallbackColor = glm::vec3(1.0f)
    );

    void update(float deltaTime);
    void render(const class Shader& shader) const;

    glm::vec3 getWorldPosition() const;
    const std::vector<std::shared_ptr<CelestialBody>>& getChildren() const;

    void addChild(std::shared_ptr<CelestialBody> child);

    void setRing(std::shared_ptr<Mesh> ringMesh, std::shared_ptr<Texture> ringTexture);
    bool hasRing() const { return ringMesh != nullptr; }
    void renderRing(const class Shader& ringShader) const;

private:
    glm::mat4 getModelMatrix() const;

    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Texture> texture;

    float size;
    float orbitRadius;
    float orbitPeriod;
    float rotationPeriod;
    float orbitInclination;   // 轨道倾角 (度)
    float orbitAngle;         // 当前轨道角度 (弧度)
    float rotationAngle;      // 当前自转角度 (弧度)
    bool isEmissive;

    bool useFallbackColor;
    glm::vec3 fallbackColor;

    CelestialBody* parent;
    std::vector<std::shared_ptr<CelestialBody>> children;
    mutable glm::vec3 worldPosition;

    // 土星环
    std::shared_ptr<Mesh> ringMesh;
    std::shared_ptr<Texture> ringTexture;
};
