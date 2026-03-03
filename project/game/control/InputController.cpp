#include "InputController.h"

InputController::InputController(int w, int h, float size) 
    : windowWidth(w), windowHeight(h), cellSize(size) {}

void InputController::HandleEvent(const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.key == SDLK_SPACE) {
            spacePressed = true;
        }
    }
}

void InputController::Update() {
    float x, y;
    Uint32 buttons = SDL_GetMouseState(&x, &y);
    
    mousePos = glm::vec2(x, y);
    leftMouseDown = (buttons & SDL_BUTTON_LMASK);
}

bool InputController::WasSpacePressed() {
    if (spacePressed) {
        spacePressed = false;
        return true;
    }
    return false;
}

int InputController::GetGridX() const {
    return static_cast<int>(mousePos.x / 16.0f);
}

int InputController::GetGridY() const {
    return static_cast<int>(mousePos.y / 16.0f);
}

