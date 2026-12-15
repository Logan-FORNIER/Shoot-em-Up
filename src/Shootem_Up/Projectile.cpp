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
}

void Projectile::Update(float deltaTime)
{
	Move(m_direction, deltaTime);
	Entity::Update(deltaTime); // Fait la mise a jour commun a tout les entités
}

bool Projectile::IsOutOfScreen(float width, float height) const
{
	float margin = 50.0f; // Marge des bords extérieurs

	if (m_position.x < -margin || m_position.x > width + margin || m_position.y < -margin || m_position.y > height + margin) { // Vérification si le projectiles est bien en dehors de l'écran avec une marge de 50 px pour être sur
		return true;
	}
	else {
		return false;
	}
}

void Projectile::DamageTarget(Entity& target) const
{
	target.TakeDamage(m_damage);
}

void Projectile::SetHitbox(float left, float right, float top, float bottom) {
	m_hitboxLeft = m_size.x * left;
	m_hitboxRight = m_size.x * right;
	m_hitboxTop = m_size.y * top;
	m_hitboxBottom = m_size.y * bottom;
}
