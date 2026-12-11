#pragma once
#include <memory>
#include <string>
#include "Entity.h"
#include "Config.h"
#include "Projectile.h"

class Enemy : public Entity
{
private:
	float m_shootCooldown;
	float m_shootTimer = 0.0f;

	std::string m_projectilePath;
	float m_projectileSpeed;
	int m_projectileDamage;
	Vector2 m_projectileSize;

public:
	Enemy(SDL_Renderer* renderer, const Config& config, Vector2 position);
	void Update(float deltaTime) override;
	std::unique_ptr<Projectile> TryShoot(SDL_Renderer* renderer);
};
