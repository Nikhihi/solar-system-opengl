#include "SolarSystem.h"
#include "CelestialBody.h"
#include "Mesh.h"
#include "Texture.h"
#include "Shader.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glad/glad.h>
#include <iostream>

// 贴图目录
static const char* TEX_DIR = "Starts/textures/";

SolarSystem::SolarSystem() : timeScale(1.0f) {
    initialize();
}

void SolarSystem::initialize() {
    // ---- 加载纹理 ----
    sunTex        = std::make_shared<Texture>((std::string(TEX_DIR) + "2k_sun.jpg").c_str());
    venusTex      = std::make_shared<Texture>((std::string(TEX_DIR) + "2k_venus.jpg").c_str());
    earthTex      = std::make_shared<Texture>((std::string(TEX_DIR) + "2k_earth_daymap.jpg").c_str());
    moonTex       = std::make_shared<Texture>((std::string(TEX_DIR) + "2k_moon.jpg").c_str());
    marsTex       = std::make_shared<Texture>((std::string(TEX_DIR) + "2k_mars.jpg").c_str());
    jupiterTex    = std::make_shared<Texture>((std::string(TEX_DIR) + "2k_jupiter.jpg").c_str());
    saturnTex     = std::make_shared<Texture>((std::string(TEX_DIR) + "2k_saturn.jpg").c_str());
    saturnRingTex = std::make_shared<Texture>((std::string(TEX_DIR) + "2k_saturn_ring_alpha.png").c_str(), true);
    uranusTex     = std::make_shared<Texture>((std::string(TEX_DIR) + "2k_uranus.jpg").c_str());
    neptuneTex    = std::make_shared<Texture>((std::string(TEX_DIR) + "2k_neptune.jpg").c_str());

    // 水星贴图缺失，使用灰色回退纹理
    mercuryTex = std::make_shared<Texture>(glm::vec3(0.6f, 0.6f, 0.6f));

    // ---- 创建网格 ----
    // 所有天体共用基础球体，渲染时通过 model matrix 缩放
    sphereMesh = Mesh::createSphere(1.0f, 64, 32);

    // ---- 创建天体层级 ----

    // 太阳 (根节点，无父天体)
    sun = std::make_shared<CelestialBody>(
        sphereMesh, sunTex,
        5.0f,    // size
        0.0f,    // orbitRadius (无轨道)
        0.0f,    // orbitPeriod
        50.0f,   // rotationPeriod (自转周期，秒)
        0.0f,    // inclination
        true     // isEmissive
    );

    // 水星 (贴图缺失，使用回退色)
    auto mercury = std::make_shared<CelestialBody>(
        sphereMesh, mercuryTex,
        0.4f, 7.0f, 1.92f, 293.0f, 7.0f,
        false, sun.get(),
        true, glm::vec3(0.6f, 0.6f, 0.6f)
    );

    // 金星
    auto venus = std::make_shared<CelestialBody>(
        sphereMesh, venusTex,
        0.95f, 11.0f, 4.96f, -1215.0f, 3.4f,
        false, sun.get()
    );

    // 地球
    auto earth = std::make_shared<CelestialBody>(
        sphereMesh, earthTex,
        1.0f, 16.0f, 8.0f, 5.0f, 0.0f,
        false, sun.get()
    );

    // 月球 (绕地球)
    auto moon = std::make_shared<CelestialBody>(
        sphereMesh, moonTex,
        0.27f, 2.5f, 0.6f, 0.375f, 5.1f,
        false, earth.get()
    );

    // 火星
    auto mars = std::make_shared<CelestialBody>(
        sphereMesh, marsTex,
        0.53f, 22.0f, 15.04f, 5.15f, 1.85f,
        false, sun.get()
    );

    // 木星
    auto jupiter = std::make_shared<CelestialBody>(
        sphereMesh, jupiterTex,
        3.0f, 32.0f, 94.88f, 2.05f, 1.3f,
        false, sun.get()
    );

    // 土星
    auto saturn = std::make_shared<CelestialBody>(
        sphereMesh, saturnTex,
        2.5f, 40.0f, 235.68f, 2.25f, 2.5f,
        false, sun.get()
    );

    // 土星环
    auto ringMesh = Mesh::createRing(1.4f, 2.2f, 128);
    saturn->setRing(std::move(ringMesh), saturnRingTex);

    // 天王星
    auto uranus = std::make_shared<CelestialBody>(
        sphereMesh, uranusTex,
        1.8f, 50.0f, 672.08f, -3.6f, 0.77f,
        false, sun.get()
    );

    // 海王星
    auto neptune = std::make_shared<CelestialBody>(
        sphereMesh, neptuneTex,
        1.7f, 58.0f, 1318.4f, 3.35f, 1.77f,
        false, sun.get()
    );

    // ---- 建立层级关系 ----
    // 注意：月球先挂在地球下，再把地球挂到太阳下
    earth->addChild(std::move(moon));
    sun->addChild(std::move(mercury));
    sun->addChild(std::move(venus));
    sun->addChild(std::move(earth));
    sun->addChild(std::move(mars));
    sun->addChild(std::move(jupiter));
    sun->addChild(std::move(saturn));
    sun->addChild(std::move(uranus));
    sun->addChild(std::move(neptune));

    // ---- 创建轨道线圈 ----
    glm::vec3 orbitColors[] = {
        glm::vec3(0.7f, 0.7f, 0.7f),   // 水星
        glm::vec3(0.9f, 0.8f, 0.5f),   // 金星
        glm::vec3(0.3f, 0.5f, 1.0f),   // 地球
        glm::vec3(0.9f, 0.4f, 0.3f),   // 火星
        glm::vec3(0.8f, 0.6f, 0.4f),   // 木星
        glm::vec3(0.9f, 0.8f, 0.5f),   // 土星
        glm::vec3(0.4f, 0.7f, 0.9f),   // 天王星
        glm::vec3(0.3f, 0.4f, 1.0f),   // 海王星
    };

    float orbitRadii[] = {7.0f, 11.0f, 16.0f, 22.0f, 32.0f, 40.0f, 50.0f, 58.0f};
    float orbitIncls[] = {7.0f, 3.4f, 0.0f, 1.85f, 1.3f, 2.5f, 0.77f, 1.77f};

    for (int i = 0; i < 8; i++) {
        OrbitData orbit;
        orbit.circleMesh = Mesh::createCircle(1.0f, 256);  // 单位圆，渲染时通过 model matrix 缩放
        orbit.color = orbitColors[i];
        orbit.radius = orbitRadii[i];
        orbit.inclination = orbitIncls[i];
        orbits.push_back(std::move(orbit));
    }

    // ---- 收集所有天体（用于渲染遍历）----
    allBodies.push_back(sun);
    for (auto& child : sun->getChildren()) {
        allBodies.push_back(child);
        for (auto& grandchild : child->getChildren()) {
            allBodies.push_back(grandchild);
        }
    }

    std::cout << "太阳系初始化完成: " << allBodies.size() << " 个天体" << std::endl;
}

void SolarSystem::update(float deltaTime) {
    float dt = deltaTime * timeScale;
    if (sun) sun->update(dt);
}

void SolarSystem::render(const Shader& planetShader, const Shader& ringShader,
                          const glm::mat4& view, const glm::mat4& projection,
                          const glm::vec3& viewPos) const {
    planetShader.use();

    // 设置共用 uniform
    planetShader.setMat4("view", &view[0][0]);
    planetShader.setMat4("projection", &projection[0][0]);
    planetShader.setVec3("viewPos", &viewPos[0]);
    planetShader.setVec3("lightColor", 1.0f, 1.0f, 0.95f);
    planetShader.setFloat("ambientStrength", 0.08f);

    // 光源在太阳位置
    glm::vec3 lightPos = getSunPosition();
    planetShader.setVec3("lightPos", &lightPos[0]);

    // 渲染所有不透明天体
    for (auto& body : allBodies) {
        body->render(planetShader);
    }

    // 渲染土星环（透明通道）
    ringShader.use();
    ringShader.setMat4("view", &view[0][0]);
    ringShader.setMat4("projection", &projection[0][0]);
    ringShader.setVec3("viewPos", &viewPos[0]);
    ringShader.setVec3("lightColor", 1.0f, 1.0f, 0.95f);
    ringShader.setFloat("ambientStrength", 0.08f);
    ringShader.setVec3("lightPos", &lightPos[0]);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    for (auto& body : allBodies) {
        if (body->hasRing()) {
            body->renderRing(ringShader);
        }
    }

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void SolarSystem::renderOrbits(const Shader& orbitShader,
                               const glm::mat4& view, const glm::mat4& projection) const {
    if (!showOrbits) return;

    orbitShader.use();
    orbitShader.setMat4("view", &view[0][0]);
    orbitShader.setMat4("projection", &projection[0][0]);

    glLineWidth(1.5f);

    for (const auto& orbit : orbits) {
        // Model matrix: 先缩放为目标半径，再绕 X 轴倾斜
        glm::mat4 model(1.0f);
        model = glm::rotate(model, glm::radians(orbit.inclination), glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::scale(model, glm::vec3(orbit.radius));

        orbitShader.setMat4("model", &model[0][0]);
        orbitShader.setVec3("orbitColor", &orbit.color[0]);

        if (orbit.circleMesh) {
            orbit.circleMesh->drawLines();
        }
    }

    glLineWidth(1.0f);
}

glm::vec3 SolarSystem::getSunPosition() const {
    return glm::vec3(0.0f);
}
