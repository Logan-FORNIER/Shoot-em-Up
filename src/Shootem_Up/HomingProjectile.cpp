#include "HomingProjectile.h"
#include "Enemy.h"

HomingProjectile::HomingProjectile(
	SDL_Renderer* renderer,
	const char* spritePath,
	Vector2 position,
	Vector2 direction,
	float speed,
	int damage,
	Vector2 size,
	bool isFromPlayer,
	Vector2 animeSize,
	int animeRow)
	: Projectile(renderer, spritePath, position, direction, speed, damage, size, isFromPlayer, animeSize, animeRow)
{
	SetupAnimation(animeSize.x, animeSize.y);
	m_anim.PlayAnimation(animeRow, 4, 0.07f);
}

void HomingProjectile::findTarget(const std::vector<Enemy*>& enemies)
{
	m_movement.Homing(*this, enemies, m_direction);
}
