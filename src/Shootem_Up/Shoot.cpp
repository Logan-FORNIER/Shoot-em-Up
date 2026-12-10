#include "Shoot.h"

Shoot::Shoot(float cooldown)
	: Attack(cooldown)
{
}

Projectile* Shoot::Fire(SDL_Renderer* renderer, const char* path, Vector2 spawnPos, Vector2 direction, float speed, int damage)
{
	if (!CanAttack()) {
		return nullptr;
	}

	ResetCooldown();
	return new Projectile(renderer, path, spawnPos, direction, speed, damage);
}