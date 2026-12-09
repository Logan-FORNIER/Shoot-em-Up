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

void InputManager::MoveKey(Drawable& form, RenderingManager& rm, float deltaTime) {
	InputManager& input = InputManager::Instance();

	input.Update();
	if (input.IsKeyDown(SDL_SCANCODE_W)) {
		if (form.GetPosition({ 0.5f, 0.0f }).y > 0.0f) {
			form.Move({ 0.0f, -300.f * deltaTime });
		}
	}
	if (input.IsKeyDown(SDL_SCANCODE_A)) {
		if (form.GetPosition({ 0.0f, 0.5f }).x > 0.0f) {
			form.Move({ -300.f * deltaTime, 0.0f });
		}
	}
	if (input.IsKeyDown(SDL_SCANCODE_S)) {
		if (form.GetPosition({ 0.5f, 1.0f }).y < rm.GetHeight()) {
			form.Move({ 0.0f, 300.f * deltaTime });
		}
	}
	if (input.IsKeyDown(SDL_SCANCODE_D)) {
		if (form.GetPosition({ 1.0f, 0.5f }).x < rm.GetWidth()) {
			form.Move({ 300.f * deltaTime, 0.0f });
		}
	}
}
