#include "CameraController.h"
#include <type_traits>

CameraController::CameraController() {}

void CameraController::Update(CameraVariant& camera, InputReader* input, float deltaTime) {
    float currentSpeed = input->IsKeyHeld(SDL_SCANCODE_LSHIFT) ? m_sprintSpeed : m_normalSpeed;
    float moveDist = currentSpeed * deltaTime;
    glm::vec2 mouseDelta = input->GetMouseDelta();

    std::visit([&](auto& cam) {
        using CameraType = std::decay_t<decltype(cam)>;

        if constexpr (std::is_same_v<CameraType, PerspectiveCamera>) {
            
            if (input->IsKeyHeld(SDL_SCANCODE_W)) cam.MoveForward(moveDist);
            if (input->IsKeyHeld(SDL_SCANCODE_S)) cam.MoveForward(-moveDist);
            if (input->IsKeyHeld(SDL_SCANCODE_A)) cam.MoveRight(-moveDist);
            if (input->IsKeyHeld(SDL_SCANCODE_D)) cam.MoveRight(moveDist);
            if (input->IsKeyHeld(SDL_SCANCODE_E)) cam.MoveUp(moveDist);
            if (input->IsKeyHeld(SDL_SCANCODE_Q)) cam.MoveUp(-moveDist);

            if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f) {
                cam.ProcessMouseMovement(mouseDelta.x, mouseDelta.y);
            }
        } 
        else if constexpr (std::is_same_v<CameraType, OrthographicCamera>) {
            
            if (input->IsKeyHeld(SDL_SCANCODE_W)) cam.MoveForward(moveDist);
            if (input->IsKeyHeld(SDL_SCANCODE_S)) cam.MoveForward(-moveDist);
            if (input->IsKeyHeld(SDL_SCANCODE_A)) cam.MoveRight(-moveDist);
            if (input->IsKeyHeld(SDL_SCANCODE_D)) cam.MoveRight(moveDist);
        }
    }, camera);
}