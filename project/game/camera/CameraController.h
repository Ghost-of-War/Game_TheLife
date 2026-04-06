#pragma once
#include "engine/scene/camera/PerspectiveCamera.h"
#include "engine/scene/camera/OrthographicCamera.h"
#include "game/input/InputReader.h"
#include <variant>

using CameraVariant = std::variant<PerspectiveCamera, OrthographicCamera>;

class CameraController {
public:
    CameraController();

    void Update(CameraVariant& camera, InputReader* input, float deltaTime);

private:
    float m_normalSpeed = 15.0f;
    float m_sprintSpeed = 35.0f;
};