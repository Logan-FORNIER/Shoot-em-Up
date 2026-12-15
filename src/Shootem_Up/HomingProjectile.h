#pragma once
#include "Projectile.h"
#include <vector>
#include <cmath>

class HomingProjectile : public Projectile
{
public:
	HomingProjectile(
		SDL_Renderer* renderer,
		const char* spritePath,
		Vector2 position,
		Vector2 direction,
		float speed,
		int damage = 10,
		Vector2 size = { 24.0f, 24.0f },
		bool isFromPlayer = true,
		Vector2 animeSize = { 16.0f, 16.0f },
		int animeRow = 0
	);

	void findTarget(std::vector<Entity*> vector);
};

