#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
private:
    // Храним позицию в 3D, даже если пока двигаем только X и Y
    glm::vec3 m_position;

public:
    Camera();

    // Методы управления
    void Move(float dx, float dy);
    void SetPosition(float x, float y);

    // Геттеры
    glm::vec3 GetPosition() const;
    glm::mat4 GetViewMatrix() const;
};