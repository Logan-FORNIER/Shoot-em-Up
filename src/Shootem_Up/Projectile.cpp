#include "Projectile.h"

Projectile::Projectile(
	SDL_Renderer* renderer,
	const char* spritePath,
	Vector2 position,
	Vector2 direction,
	float speed,
	int damage,
	Vector2 size,
	bool isFromPlayer,
	Vector2 animeSize,
	int animeRow
)
	: Entity(renderer, spritePath, position, size, speed, 1, size.x * 0.5f),
	m_direction(direction.Normalized()),
	m_damage(damage),
	m_isFromPlayer(isFromPlayer)
{
	SetupAnimation(animeSize.x, animeSize.y);
	m_anim.PlayAnimation(animeRow, 4, 0.07f);
	if (!isFromPlayer) {
		m_flip = SDL_FLIP_HORIZONTAL;
	}
}

void Projectile::Update(float deltaTime)
{
	m_movement.Straight(*this, m_direction, deltaTime);
	Entity::Update(deltaTime); // Fait la mise a jour commun a tout les entités
}

void Projectile::DamageTarget(Entity& target) const
{
	target.TakeDamage(m_damage);
}

void Projectile::SetHitbox(float left, float right, float top, float bottom) {
	m_hitboxLeft = left;
	m_hitboxRight = right;
	m_hitboxTop = top;
	m_hitboxBottom = bottom;
}
