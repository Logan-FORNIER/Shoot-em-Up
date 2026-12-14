#pragma once
#include <memory>
#include <string>
#include "Entity.h"
#include "Config.h"
#include "Projectile.h"

class Enemy : public Entity
{
protected:
	int m_contactDamage = 0;

	Enemy(
		SDL_Renderer* renderer,
		const char* spritePath,
		Vector2 position,
		Vector2 size,
		float speed,
		int health,
		float radius,
		int contactDamage
	);

private:
	float m_shootCooldown;
	float m_shootTimer = 0.0f;
	float m_stopX;

	std::string m_projectilePath;
	float m_projectileSpeed;
	int m_projectileDamage;
	Vector2 m_projectileSize;

public:
	Enemy(SDL_Renderer* renderer, const Config& config, Vector2 position, float stopX, float screenHeight);
	virtual void Update(float deltaTime, Vector2 playerPos);
	virtual std::unique_ptr<Projectile> TryShoot(SDL_Renderer* renderer);
	int GetContactDamage() const { return m_contactDamage; }
};
