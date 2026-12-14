#pragma once
#include "Enemy.h"

class KamikazeEnemy : public Enemy
{
public:
	KamikazeEnemy(SDL_Renderer* renderer, const Config& config, Vector2 pos, float screenHeight);

	void Update(float deltaTime, Vector2 playerPos) override;
	std::unique_ptr<Projectile> TryShoot(SDL_Renderer* renderer) override;
};

