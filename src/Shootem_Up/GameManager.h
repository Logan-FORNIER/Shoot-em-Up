#pragma once
#include "InputManager.h"
#include "RenderingManager.h"
#include "player.h"
#include "Circle.h"

class GameManager
{
private:
	Circle m_c1{50};
	bool isRunning = false;
	Player pl;

public:
	GameManager() = default;

	void Initialize(float w, float h, SDL_Renderer* renderer, RenderingManager& rm);
	void Loop(SDL_Renderer* renderer, RenderingManager& rm);
	void Shutdown();
};

