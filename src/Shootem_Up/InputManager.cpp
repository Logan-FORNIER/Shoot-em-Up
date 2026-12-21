#include "InputManager.h"

void InputManager::Update() {
    SDL_Event event;

    for (int i = 0; i < SDL_SCANCODE_COUNT; ++i) {
        m_keysPressed[i] = false;
    }

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) // Si ont veut quitter alors ont passe la var quitRequested a true
            m_quitRequested = true;

        if (event.type == SDL_EVENT_KEY_DOWN) {
            m_keysDown[event.key.scancode] = true;
            if (!event.key.repeat) {
                m_keysPressed[event.key.scancode] = true;
            }
        }

        if (event.type == SDL_EVENT_KEY_UP) // Désenregistre l'appue d'une touche dans le tableau d'état
            m_keysDown[event.key.scancode] = false;

        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) { 
            if (event.button.button < MOUSE_BUTTON_COUNT) 
                m_mouseButtonsDown[event.button.button] = true; // Enregistre l'appuie de la soursi dans le tableau
            m_mousePosition = { event.button.x, event.button.y }; // Ont enregistre la position de la souris
        }

        if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
            if (event.button.button < MOUSE_BUTTON_COUNT)
                m_mouseButtonsDown[event.button.button] = false;
            m_mousePosition = { event.button.x, event.button.y };
        }
    }
}

bool InputManager::IsKeyDown(SDL_Scancode scancode) const
{
    bool isPressed = m_keysDown[scancode];
    return isPressed;
}

bool InputManager::IsKeyPressed(SDL_Scancode scancode) const
{
    bool isPressed = m_keysPressed[scancode];
    return isPressed;
}

bool InputManager::IsMouseButtonDown(Uint8 button) const
{
    if (button >= MOUSE_BUTTON_COUNT) {
        return false;
    }

    bool isPressed = m_mouseButtonsDown[button];
    return isPressed;
}