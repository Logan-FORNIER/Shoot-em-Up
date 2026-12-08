#include "pch.h"
#include "RenderingManager.h"

bool RenderingManager::CreateWindows() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation impossible : %s", SDL_GetError());
        return false;
    }

    SDL_DisplayID display = SDL_GetPrimaryDisplay();
    const SDL_DisplayMode* mode = SDL_GetDesktopDisplayMode(display);
    if (!mode) {
        SDL_Log("Mode d'affichage introuvable : %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    m_width = static_cast<float>(mode->w);
    m_height = static_cast<float>(mode->h);

    if (!SDL_CreateWindowAndRenderer(
        "Test SDL3", mode->w, mode->h, 0, &m_window, &m_renderer)) {
        SDL_Log("Creation impossible : %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    DrawColor();
    CleanRenderer();

    return true;
}

void RenderingManager::DrawColor() { 
    SDL_SetRenderDrawColor(m_renderer, 30, 40, 60, 255); 
}