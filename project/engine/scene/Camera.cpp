#include "Camera.h"

Camera::Camera() : m_position(0.0f, 0.0f, 1.0f) {
}

void Camera::Move(float dx, float dy) {
    m_position.x += dx;
    m_position.y += dy;
}

void Camera::SetPosition(float x, float y) {
    m_position.x = x;
    m_position.y = y;
}

glm::vec3 Camera::GetPosition() const {
    return m_position;
}

glm::mat4 Camera::GetViewMatrix() const {
    glm::vec3 target = glm::vec3(m_position.x, m_position.y, 0.0f);
    
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

    return glm::lookAt(m_position, target, up);
}