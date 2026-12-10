#include "Projectile.h"

Projectile::Projectile(SDL_Renderer* renderer, const char* path, Vector2 position, Vector2 direction, float speed, int damage, Vector2 size)
	: Entity(renderer, path, 1, speed, position, size),
	m_damage(damage),
	m_projectileSpeed(speed),
	m_direction(direction),
	m_sprite(renderer, path, size)
{
	m_sprite.m_srcRect = { 0.0f, 0.0f, 16.0f, 16.0f };
	m_anim.frameWidth = 16.0f;
	m_anim.frameHeight = 16.0f;
	m_anim.Play(0, 4, 0.07f);

	m_sprite.SetPosition({
		position.x - m_sprite.m_dstRect.w * 0.5f,
		position.y - m_sprite.m_dstRect.h * 0.5f
	});
}

void Projectile::Update(float deltaTime)
{
	Movement* movement = GetMovement();
	if (movement) {
		movement->Move(deltaTime, m_direction);
		Vector2 pos = movement->GetPosition();
		m_sprite.SetPosition({
			pos.x - m_sprite.m_dstRect.w * 0.5f,
			pos.y - m_sprite.m_dstRect.h * 0.5f
		});
	}

	m_anim.Update(deltaTime, m_sprite.m_srcRect);
}

void Projectile::Draw(SDL_Renderer* renderer)
{
	m_sprite.Draw(renderer);
}

bool Projectile::IsOutOfBounds(float width, float height) const
{
	Movement* movement = GetMovement();
	if (!movement) {
		return true;
	}

	Vector2 pos = movement->GetPosition();
	float margin = 50.0f;
	return pos.x < -margin || pos.x > width + margin || pos.y < -margin || pos.y > height + margin;
}

void Projectile::DamageTarget(Entity* target)
{
	target->TakeDamage(m_damage);
}
