#include "PerspectiveCamera.h"

PerspectiveCamera::PerspectiveCamera(float fov, float aspectRatio, float nearClip, 
float farClip): m_fov(fov), m_nearClip(nearClip), m_farClip(farClip) 
{
    m_projectionMatrix = glm::perspective(glm::radians(fov), aspectRatio, nearClip, farClip);
    RecalculateViewMatrix();
}

void PerspectiveCamera::SetPosition(const glm::vec3& position) {
    m_position = position;
    RecalculateViewMatrix();
}

void PerspectiveCamera::MoveForward(float distance) {
    m_position += m_front * distance;
    RecalculateViewMatrix();
}

void PerspectiveCamera::MoveRight(float distance) {
    m_position += m_right * distance;
    RecalculateViewMatrix();
}

void PerspectiveCamera::MoveUp(float distance) {
    m_position += m_worldUp * distance;
    RecalculateViewMatrix();
}

void PerspectiveCamera::ProcessMouseMovement(float xOffset, float yOffset) {
    float sensitivity = 0.1f;
    m_yaw += xOffset * sensitivity;
    m_pitch += yOffset * sensitivity;

    if (m_pitch > 89.0f) m_pitch = 89.0f;
    if (m_pitch < -89.0f) m_pitch = -89.0f;

    RecalculateViewMatrix();
}

void PerspectiveCamera::RecalculateViewMatrix() {
    glm::vec3 front;
    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    m_front = glm::normalize(front);

    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up = glm::normalize(glm::cross(m_right, m_front));

    m_viewMatrix = glm::lookAt(m_position, m_position + m_front, m_up);
}

void PerspectiveCamera::UpdateProjection(float width, float height) {
    if (height == 0.0f) height = 1.0f;
    float aspectRatio = width / height;
    m_projectionMatrix = glm::perspective(glm::radians(m_fov), aspectRatio, m_nearClip, m_farClip);
}