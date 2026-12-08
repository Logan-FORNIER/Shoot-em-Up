#pragma once
#include "InputManager.h"
#include "Circle.h"

class GameManager
{
private:
	Circle m_c1{50};
	bool isRunning = false;

public:
	GameManager() = default;

	void Initialize(float w, float h, SDL_Renderer* renderer);
	void Loop(SDL_Renderer* renderer);
	void Shutdown();
};

