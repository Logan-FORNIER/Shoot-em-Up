#pragma once
#include <string>
#include "Projectile.h"
#include "Vector2.h"
#include "Enemy.h"
#include "Config.h"

class SawEnemy : public Enemy
{
private:
	Vector2 m_target;
	float m_shootTimer = 0.0f;
	float m_shootCooldown = 0.0f;
	std::string m_projectilePath;
	float m_projectileSpeed = 0.0f;
	int m_projectileDamage = 1;
	Vector2 m_projectileSize;

public:
	SawEnemy(SDL_Renderer* renderer, const Config& config, Vector2 pos, float screenHeight);

	void Update(float deltaTime, Vector2 playerPos) override;
	Projectile* TryShoot(SDL_Renderer* renderer) override;
	void TakeDamage(int damage) override;

};

