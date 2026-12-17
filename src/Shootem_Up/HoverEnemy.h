#pragma once
#include "Enemy.h"
#include <string>
#include "Config.h"
#include "Vector2.h"
#include "Projectile.h"

class HoverEnemy : public Enemy
{
private:
	float m_shootCooldown = 0.0f;
	float m_shootTimer = 0.0f;

	float m_stopX = 0.0f;

	std::string m_projectilePath;
	float m_projectileSpeed = 0.0f;
	int m_projectileDamage = 0;
	Vector2 m_projectileSize;

	float m_projHitBoxLeft;
	float m_projHitBoxRight;
	float m_projHitBoxTop;
	float m_projHitBoxBottom;

public:
	void Update(float deltaTime, Vector2 playerPos) override;
	Projectile* TryShoot(SDL_Renderer* renderer) override;

	HoverEnemy(SDL_Renderer* renderer, const Config& config, Vector2 position, float screenWidth, float screenHeight);
};

