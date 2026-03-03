#pragma once
#include <SDL3/SDL.h>
#include <string>

class Window{
private:
    SDL_Window* m_window = nullptr;

    bool m_shouldClose = false;
    bool m_wasResized = false;

    int m_width;
    int m_height;

    bool m_leftMouseClicked = false;
    float m_mouseX = 0.0f;
    float m_mouseY = 0.0f;
public:
    Window(const std::string& title, int width, int height);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    
    void pollEvents();

    bool shouldClose() const {return m_shouldClose;}
    bool wasResized() const {return m_wasResized;}
    void resetResizeFlag() { m_wasResized = false; }

    SDL_Window* getNativeWindow() const { return m_window; }
    int getHeight() const {return m_height;}
    int getWidth() const {return m_width;}

    bool wasLeftMouseClicked() const { return m_leftMouseClicked; }
    float getMouseX() const { return m_mouseX; }
    float getMouseY() const { return m_mouseY; }

    void getFramebufferSize(int& width, int& height) const;
    void resetMouseClick() { m_leftMouseClicked = false; }
    
};