#pragma once
#include <SDL3/SDL.h>

class RenderingManager
{
private:
    SDL_Window* m_window = nullptr;
    SDL_Renderer* m_renderer = nullptr;
    float m_width = 0.0f;
    float m_height = 0.0f;

public:

    bool CreateWindows();

    void RenderPresent() { SDL_RenderPresent(m_renderer); }
    void DrawColor();
    void CleanRenderer() { SDL_RenderClear(m_renderer); }

    void DeleteRenderer() { SDL_DestroyRenderer(m_renderer); }
    void DeleteWindows() { SDL_DestroyWindow(m_window); }

    SDL_Renderer* GetRenderer() const { return m_renderer; }
    SDL_Window* GetWindow() const { return m_window; }
    float GetWidth() const { return m_width; }
    float GetHeight() const { return m_height; }

    RenderingManager() = default;
};

