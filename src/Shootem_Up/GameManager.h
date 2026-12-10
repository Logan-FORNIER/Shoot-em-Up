#pragma once
#include <SDL3/SDL.h>

#include <iostream>
#include <vector>

#include "InputManager.h"
#include "Config.h"
#include "RenderingManager.h"
#include "Projectile.h"
#include "player.h"
#include "Circle.h"

class GameManager
{
private:
	Circle m_c1{ 50 };
	Circle m_c2{ 30 };
	bool isRunning = false;
	Player* m_player = nullptr;
	std::vector<Projectile*> m_projectiles;

public:
	GameManager() = default;

	void Initialize(float w, float h, SDL_Renderer* renderer, RenderingManager& rm, const Config& config);
	void Loop(SDL_Renderer* renderer, RenderingManager& rm, const Config& config);
	void Shutdown();
};

