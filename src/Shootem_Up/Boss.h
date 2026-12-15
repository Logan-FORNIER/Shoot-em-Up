#pragma once
#include "Enemy.h"
#include "Entity.h"

class Boss : public Enemy
{
private:
	float m_stopX = 0.0f;

public:
	Boss(SDL_Renderer* renderer, const Config& config, Vector2 position, float screenWidth, float screenHeight);

	void Update(float deltaTime, Vector2 playerPos) override;
	Projectile* TryShoot(SDL_Renderer* renderer) override;
};

