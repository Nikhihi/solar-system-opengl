#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <algorithm>

Camera::Camera(glm::vec3 target, float radius)
    : target(target), radius(radius), theta(0.0f), phi(30.0f) {
    updatePosition();
}

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(position, target, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::vec3 Camera::getPosition() const {
    return position;
}

void Camera::processMouseMovement(float dx, float dy) {
    const float sensitivity = 0.3f;
    theta -= dx * sensitivity;
    phi += dy * sensitivity;

    // 限制仰角，防止视角翻转
    phi = std::clamp(phi, -89.0f, 89.0f);

    updatePosition();
}

void Camera::processScroll(float dy) {
    const float sensitivity = 2.0f;
    radius -= dy * sensitivity;
    radius = std::clamp(radius, 5.0f, 200.0f);
    updatePosition();
}

void Camera::setTarget(const glm::vec3& t) {
    target = t;
    updatePosition();
}

void Camera::updatePosition() {
    float phiRad = glm::radians(phi);
    float thetaRad = glm::radians(theta);
    position.x = target.x + radius * cosf(phiRad) * cosf(thetaRad);
    position.y = target.y + radius * sinf(phiRad);
    position.z = target.z + radius * cosf(phiRad) * sinf(thetaRad);
}
