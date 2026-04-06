#pragma once
#include <SDL3/SDL.h>
#include <glm/glm.hpp>
#include <cstring>

class InputReader {
public:
    InputReader();

    void Update();

    bool IsKeyHeld(SDL_Scancode key) const;
    bool IsKeyPressed(SDL_Scancode key) const;

    bool IsMouseButtonHeld(int button) const;
    bool IsMouseButtonPressed(int button) const;
    
    glm::vec2 GetMousePosition() const;
    glm::vec2 GetMouseDelta() const;

    void SetRelativeMouseMode(bool enable);

private:
    const bool* m_currentKeyStates;
    bool m_previousKeyStates[SDL_SCANCODE_COUNT];

    Uint32 m_currentMouseState;
    Uint32 m_previousMouseState;

    glm::vec2 m_mousePos;
    glm::vec2 m_prevMousePos;
    glm::vec2 m_mouseDelta;
};