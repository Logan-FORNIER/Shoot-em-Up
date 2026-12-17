#pragma once
#include <SDL3/SDL.h>
#include "Enemy.h"
#include "Config.h"

class KamikazeEnemy : public Enemy
{
public:
	KamikazeEnemy(SDL_Renderer* renderer, const Config& config, Vector2 pos, float screenHeight);

	void Update(float deltaTime, Vector2 playerPos) override;
};

