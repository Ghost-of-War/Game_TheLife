#pragma once
#include <SDL3/SDL.h>
#include <glm/glm.hpp>

class InputController {
private:
    int windowWidth, windowHeight;
    float cellSize;
    
    glm::vec2 mousePos;
    bool leftMouseDown = false;
    bool spacePressed = false;

public:
    InputController(int w, int h, float size);
    
    void HandleEvent(const SDL_Event& event);
    void Update();

    bool IsLeftMouseDown() const { return leftMouseDown; }
    bool WasSpacePressed();
    
    int GetGridX() const;
    int GetGridY() const;
};