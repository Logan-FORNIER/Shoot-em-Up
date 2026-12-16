#pragma once
#include "Enemy.h"
#include "Config.h"

class SawEnemy : public Enemy
{
private:
	Vector2 m_target;

public:
	SawEnemy(SDL_Renderer* renderer, const Config& config, Vector2 pos, float screenHeight);

	void Update(float deltaTime, Vector2 playerPos) override;
	Projectile* TryShoot(SDL_Renderer* renderer) override;

};

