#pragma once
#include <SDL3/SDL.h>

#include "Drawable.h"
#include "RenderingManager.h"
#include "Vector2.h"

class InputManager
{
private:
	static constexpr int MOUSE_BUTTON_COUNT = 8;

	bool m_quitRequested = false;
	bool m_keysDown[SDL_SCANCODE_COUNT] = {};
	bool m_mouseButtonsDown[MOUSE_BUTTON_COUNT] = {};
	Vector2 m_mousePosition = { 0.0f, 0.0f };

	InputManager() {}
	~InputManager() {}

public:
	static InputManager& Instance() {
		static InputManager instance;
		return instance;
	}

	void Update();
	bool IsQuitRequested() const { return m_quitRequested; }
	bool IsKeyDown(SDL_Scancode scancode) const;
	bool IsMouseButtonDown(Uint8 button) const;
	Vector2 GetMousePosition() const { return m_mousePosition; }
};

