#include "Enemy.h"

Enemy::Enemy(SDL_Renderer* renderer, const char* spritePath, Vector2 position, Vector2 size, float speed, int health, float radius, int contactDamage)
	: Entity(renderer, spritePath, position, size, speed, health, radius),
	m_contactDamage(contactDamage)
{
	m_flip = SDL_FLIP_HORIZONTAL;
}

Projectile* Enemy::TryShoot(SDL_Renderer* renderer)
{
	return nullptr;
}

void Enemy::TryShootArc(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles) {
	return;
}

void Enemy::TryShootPhase2(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles)
{
	return;
}
