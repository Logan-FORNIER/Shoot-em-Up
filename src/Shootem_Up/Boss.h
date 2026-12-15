#pragma once
#include "Enemy.h"
#include "Entity.h"

class Boss : public Enemy
{
private:
	float m_stopX = 0.0f;
	float m_shootTimer = 0.0f;
	float m_shootCooldown = 0.0f;

	bool isCharging = false;
	bool isShoot = false;

	Animation m_chargeAnim;
	Sprite* m_chargeSprite = nullptr;

	std::string m_projectilePath;
	float m_projectileSpeed = 0.0f;
	int m_projectileDamage = 1;
	Vector2 m_projectileSize = { 150.0f, 150.0f };

public:
	Boss(SDL_Renderer* renderer, const Config& config, Vector2 position, float screenWidth, float screenHeight);
	//~Boss() override;

	void Update(float deltaTime, Vector2 playerPos) override;
	void Draw(SDL_Renderer* renderer) const override;
	Projectile* TryShoot(SDL_Renderer* renderer) override;

	bool GetIsCharging() const { return isCharging; }
	bool GetIsShoot() const { return isShoot; }
};

