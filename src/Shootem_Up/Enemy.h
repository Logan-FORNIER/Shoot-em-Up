#pragma once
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
	Enemy(SDL_Renderer* renderer, const Config& config, Vector2 position, float screenWidth, float screenHeight);
	virtual void Update(float deltaTime, Vector2 playerPos);
	virtual Projectile* TryShoot(SDL_Renderer* renderer);
	virtual void TryShootArc(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles);
	virtual void TryShootPhase2(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles);
	int GetContactDamage() const { return m_contactDamage; }
};
