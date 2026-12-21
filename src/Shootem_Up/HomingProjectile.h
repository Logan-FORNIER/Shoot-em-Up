#pragma once
#include "Projectile.h"
#include <vector>
#include "Vector2.h"

class Enemy;

class HomingProjectile : public Projectile
{
private:
	int m_targetIndex = -1;

	float m_angle = 0.0f;

public:
	HomingProjectile(
		SDL_Renderer* renderer,
		const char* spritePath,
		Vector2 position,
		Vector2 direction,
		float speed,
		int damage = 3,
		Vector2 size = { 12.0f, 12.0f },
		bool isFromPlayer = true,
		Vector2 animeSize = { 16.0f, 16.0f },
		int animeRow = 0
	);

	void findTarget(const std::vector<Enemy*>& enemies);
	void OnEnemyRemoved(int index);
	void Draw(SDL_Renderer* renderer) const override;
};

