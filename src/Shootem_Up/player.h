#pragma once
#include <string>
#include "Entity.h"
#include "Config.h"
#include "Projectile.h"
#include "HomingProjectile.h"

class Player : public Entity
{
private:
	float m_shootCooldown;
	float m_homingShotCooldown;
	float m_shootTimer = 0.0f;
	float m_homingShotTimer = 0.0f;

	float m_invincibleDuration = 1.5f;
	float m_invincibleTimer = 0.0f;
	bool m_invincible = false;

	std::string m_projectilePath;
	std::string m_homingSpritePath;
	float m_projectileSpeed;
	int m_projectileDamage;
	Vector2 m_projectileSize;

	float m_projHitBoxLeft;
	float m_projHitBoxRight;
	float m_projHitBoxTop;
	float m_projHitBoxBottom;

public:
	Player(SDL_Renderer* renderer, const Config& config, Vector2 startPos, float screenHeight);

	void Input(float screenWidth, float screenHeight, float deltaTime);
	void Update(float deltaTime) override;
	void TakeDamage(int damage) override;
	bool GetIsInvincible() const { return m_invincible; }
	Projectile* TryShoot(SDL_Renderer* renderer);
	HomingProjectile* TryShootHoming(SDL_Renderer* renderer);
};
