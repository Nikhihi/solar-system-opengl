#pragma once

#include <glm/glm.hpp>

class Camera {
public:
    Camera(glm::vec3 target = glm::vec3(0.0f), float radius = 50.0f);

    glm::mat4 getViewMatrix() const;
    glm::vec3 getPosition() const;

    void processMouseMovement(float dx, float dy);
    void processScroll(float dy);

    void setTarget(const glm::vec3& target);

private:
    void updatePosition();

    glm::vec3 target;
    float radius;
    float theta;       // 方位角 (度)
    float phi;         // 仰角 (度)
    glm::vec3 position;
};
