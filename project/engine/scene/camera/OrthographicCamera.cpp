#include "OrthographicCamera.h"

OrthographicCamera::OrthographicCamera(float left, float right, float bottom, float top) {
    m_projectionMatrix = glm::ortho(left, right, bottom, top, -100.0f, 100.0f);
    RecalculateViewMatrix();
}

void OrthographicCamera::SetPosition(const glm::vec3& position) {
    m_position = position;
    RecalculateViewMatrix();
}

void OrthographicCamera::MoveForward(float distance) {
    m_position.y += distance;
    RecalculateViewMatrix();
}

void OrthographicCamera::MoveRight(float distance) {
    m_position.x += distance;
    RecalculateViewMatrix();
}

void OrthographicCamera::RecalculateViewMatrix() {
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), m_position);
    m_viewMatrix = glm::inverse(transform);
}

void OrthographicCamera::UpdateProjection(float width, float height) {
    float halfW = width / 2.0f;
    float halfH = height / 2.0f;
    m_projectionMatrix = glm::ortho(-halfW, halfW, -halfH, halfH, -100.0f, 100.0f);
}