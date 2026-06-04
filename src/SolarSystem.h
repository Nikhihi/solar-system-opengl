#pragma once

#include <memory>
#include <vector>
#include <string>
#include <glm/glm.hpp>

class CelestialBody;
class Mesh;
class Texture;
class Shader;

struct OrbitData {
    std::shared_ptr<Mesh> circleMesh;
    glm::vec3 color;
    float radius;
    float inclination;  // 轨道倾角（度）
};

class SolarSystem {
public:
    SolarSystem();

    void update(float deltaTime);
    void render(const Shader& planetShader, const Shader& ringShader,
                const glm::mat4& view, const glm::mat4& projection,
                const glm::vec3& viewPos) const;
    void renderOrbits(const Shader& orbitShader,
                      const glm::mat4& view, const glm::mat4& projection) const;

    glm::vec3 getSunPosition() const;

    // 时间控制
    void setTimeScale(float scale) { timeScale = scale; }
    float getTimeScale() const { return timeScale; }

    // 轨道显隐
    bool showOrbits = true;

private:
    void initialize();

    std::shared_ptr<CelestialBody> sun;
    std::vector<std::shared_ptr<CelestialBody>> allBodies;

    // 轨道数据
    std::vector<OrbitData> orbits;

    // 共享的球体网格
    std::shared_ptr<Mesh> sphereMesh;

    // 纹理
    std::shared_ptr<Texture> sunTex;
    std::shared_ptr<Texture> mercuryTex;
    std::shared_ptr<Texture> venusTex;
    std::shared_ptr<Texture> earthTex;
    std::shared_ptr<Texture> moonTex;
    std::shared_ptr<Texture> marsTex;
    std::shared_ptr<Texture> jupiterTex;
    std::shared_ptr<Texture> saturnTex;
    std::shared_ptr<Texture> saturnRingTex;
    std::shared_ptr<Texture> uranusTex;
    std::shared_ptr<Texture> neptuneTex;

    float timeScale;
};
