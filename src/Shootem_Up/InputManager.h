#pragma once
#include <SDL3/SDL.h>

#include "Drawable.h"
#include "RenderingManager.h"

class InputManager
{
private:
	bool m_quitRequested = false;
	bool m_keysDown[SDL_SCANCODE_COUNT] = {};

	InputManager() {}
	~InputManager() {}

public:
	static InputManager& Instance() {
		static InputManager instance;
		return instance;
	}

	void Update();
	void MoveKey(Drawable& form, RenderingManager& rm, float deltaTime);
	bool IsQuitRequested() const { return m_quitRequested; }
	bool IsKeyDown(SDL_Scancode scancode) const;
};

