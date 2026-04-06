#include "InputReader.h"

InputReader::InputReader() {
    std::memset(m_previousKeyStates, 0, sizeof(m_previousKeyStates));
    m_currentMouseState = 0;
    m_previousMouseState = 0;
    m_mousePos = glm::vec2(0.0f);
    m_prevMousePos = glm::vec2(0.0f);
    m_mouseDelta = glm::vec2(0.0f);
    
    int numKeys;
    m_currentKeyStates = SDL_GetKeyboardState(&numKeys);
}

void InputReader::Update() {
    std::memcpy(m_previousKeyStates, m_currentKeyStates, sizeof(m_previousKeyStates));
    m_previousMouseState = m_currentMouseState;
    m_prevMousePos = m_mousePos;

    float mouseX, mouseY;
    m_currentMouseState = SDL_GetMouseState(&mouseX, &mouseY);
    m_mousePos = glm::vec2(mouseX, mouseY);

    m_mouseDelta = m_mousePos - m_prevMousePos;
}

bool InputReader::IsKeyHeld(SDL_Scancode key) const {
    return m_currentKeyStates[key];
}

bool InputReader::IsKeyPressed(SDL_Scancode key) const {
    return m_currentKeyStates[key] && !m_previousKeyStates[key];
}

bool InputReader::IsMouseButtonHeld(int button) const {
    return (m_currentMouseState & SDL_BUTTON_MASK(button)) != 0;
}

bool InputReader::IsMouseButtonPressed(int button) const {
    bool isDownNow = (m_currentMouseState & SDL_BUTTON_MASK(button)) != 0;
    bool wasDownBefore = (m_previousMouseState & SDL_BUTTON_MASK(button)) != 0;
    return isDownNow && !wasDownBefore;
}

glm::vec2 InputReader::GetMousePosition() const { return m_mousePos; }
glm::vec2 InputReader::GetMouseDelta() const { return m_mouseDelta; }

void InputReader::SetRelativeMouseMode(bool enable) {
    SDL_Window* window = SDL_GetKeyboardFocus();
    
    if (window != nullptr) {
        SDL_SetWindowRelativeMouseMode(window, enable);
    }
}