#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class OrthographicCamera {
public:
    OrthographicCamera() = default;
    OrthographicCamera(float left, float right, float bottom, float top);

    const glm::mat4& GetProjectionMatrix() const { return m_projectionMatrix; }
    const glm::mat4& GetViewMatrix() const { return m_viewMatrix; }
    const glm::vec3& GetPosition() const { return m_position; }

    void SetPosition(const glm::vec3& position);
    void MoveForward(float distance);
    void MoveRight(float distance);
    void MoveUp(float distance);
    void ProcessMouseMovement(float xOffset, float yOffset);
    void UpdateProjection(float width, float height);

private:
    void RecalculateViewMatrix();

    glm::mat4 m_projectionMatrix{1.0f};
    glm::mat4 m_viewMatrix{1.0f};
    glm::vec3 m_position{0.0f, 0.0f, 0.0f};
};