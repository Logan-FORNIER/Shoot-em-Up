#include "pch.h"
#include "InputManager.h"

void InputManager::Update() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT)
            m_quitRequested = true;

        if (event.type == SDL_EVENT_KEY_DOWN)
            m_keysDown[event.key.scancode] = true;

        if (event.type == SDL_EVENT_KEY_UP)
            m_keysDown[event.key.scancode] = false;
    }
}

bool InputManager::IsKeyDown(SDL_Scancode scancode) const {
    return m_keysDown[scancode];
}
