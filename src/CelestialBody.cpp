#include "CelestialBody.h"
#include "Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include <glm/gtc/constants.hpp>
#include <cmath>

CelestialBody::CelestialBody(
    std::shared_ptr<Mesh> m,
    std::shared_ptr<Texture> tex,
    float sz,
    float oRadius,
    float oPeriod,
    float rPeriod,
    float inclination,
    bool emissive,
    CelestialBody* p,
    bool fallback,
    glm::vec3 fallbackCol)
    : mesh(std::move(m)), texture(std::move(tex)),
      size(sz), orbitRadius(oRadius), orbitPeriod(oPeriod),
      rotationPeriod(rPeriod), orbitInclination(inclination),
      orbitAngle(0.0f), rotationAngle(0.0f),
      isEmissive(emissive),
      useFallbackColor(fallback), fallbackColor(fallbackCol),
      parent(p) {
}

void CelestialBody::update(float deltaTime) {
    const float TWO_PI = 2.0f * glm::pi<float>();

    // 推进轨道角度
    if (orbitPeriod > 0.0f) {
        orbitAngle += (TWO_PI / orbitPeriod) * deltaTime;
        orbitAngle = fmodf(orbitAngle, TWO_PI);
    }

    // 推进自转角度
    if (rotationPeriod != 0.0f) {
        float direction = (rotationPeriod > 0.0f) ? 1.0f : -1.0f;
        rotationAngle += direction * (TWO_PI / fabsf(rotationPeriod)) * deltaTime;
        rotationAngle = fmodf(rotationAngle, TWO_PI);
    }

    // 递归更新子天体
    for (auto& child : children) {
        child->update(deltaTime);
    }
}

glm::vec3 CelestialBody::getWorldPosition() const {
    if (parent == nullptr) {
        return glm::vec3(0.0f);
    }

    // 计算相对于父天体的位置
    float inclRad = glm::radians(orbitInclination);
    glm::vec3 localPos(
        orbitRadius * cosf(orbitAngle),
        0.0f,
        orbitRadius * sinf(orbitAngle)
    );

    // 绕 X 轴旋转（轨道倾角）
    float cosI = cosf(inclRad);
    float sinI = sinf(inclRad);
    glm::vec3 tiltedPos(
        localPos.x,
        localPos.y * cosI - localPos.z * sinI,
        localPos.y * sinI + localPos.z * cosI
    );

    return parent->getWorldPosition() + tiltedPos;
}

glm::mat4 CelestialBody::getModelMatrix() const {
    glm::mat4 model(1.0f);

    // 获取世界位置并平移
    glm::vec3 pos = getWorldPosition();
    model = glm::translate(model, pos);

    // 自转
    model = glm::rotate(model, rotationAngle, glm::vec3(0.0f, 1.0f, 0.0f));

    // 缩放
    model = glm::scale(model, glm::vec3(size));

    return model;
}

void CelestialBody::render(const Shader& shader) const {
    // 更新缓存的世界位置
    worldPosition = getWorldPosition();

    glm::mat4 model = getModelMatrix();
    shader.setMat4("model", &model[0][0]);
    shader.setBool("isEmissive", isEmissive);
    shader.setBool("useFallbackColor", useFallbackColor);
    shader.setVec3("fallbackColor", &fallbackColor[0]);

    if (texture) {
        texture->bind(0);
        shader.setInt("texture1", 0);
    }

    if (mesh) {
        mesh->draw();
    }
}

void CelestialBody::renderRing(const Shader& ringShader) const {
    if (!ringMesh || !ringTexture) return;

    glm::mat4 model(1.0f);
    glm::vec3 pos = getWorldPosition();
    model = glm::translate(model, pos);

    // 环与行星相同的倾角
    float inclRad = glm::radians(orbitInclination);
    model = glm::rotate(model, inclRad, glm::vec3(1.0f, 0.0f, 0.0f));

    ringShader.setMat4("model", &model[0][0]);

    ringTexture->bind(0);
    ringShader.setInt("texture1", 0);

    ringMesh->draw();
}

const std::vector<std::shared_ptr<CelestialBody>>& CelestialBody::getChildren() const {
    return children;
}

void CelestialBody::addChild(std::shared_ptr<CelestialBody> child) {
    children.push_back(std::move(child));
}

void CelestialBody::setRing(std::shared_ptr<Mesh> rm, std::shared_ptr<Texture> rt) {
    ringMesh = std::move(rm);
    ringTexture = std::move(rt);
}
