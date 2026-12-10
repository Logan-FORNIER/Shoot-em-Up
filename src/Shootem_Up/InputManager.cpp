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

        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            if (event.button.button < MOUSE_BUTTON_COUNT)
                m_mouseButtonsDown[event.button.button] = true;
            m_mousePosition = { event.button.x, event.button.y };
        }

        if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
            if (event.button.button < MOUSE_BUTTON_COUNT)
                m_mouseButtonsDown[event.button.button] = false;
            m_mousePosition = { event.button.x, event.button.y };
        }
    }
}

bool InputManager::IsKeyDown(SDL_Scancode scancode) const {
    return m_keysDown[scancode];
}

bool InputManager::IsMouseButtonDown(Uint8 button) const {
    if (button >= MOUSE_BUTTON_COUNT)
        return false;
    return m_mouseButtonsDown[button];
}
