#include "Entity.h"

Entity::Entity(
	SDL_Renderer* renderer,
	const char* spritePath,
	Vector2 position,
	Vector2 size,
	float speed,
	int health,
	float radius
)
	: m_position(position),
	m_size(size),
	m_speed(speed),
	m_radius(radius),
	m_maxHealth(health),
	m_currentHealth(health),
	m_sprite(renderer, spritePath, size)
{
	m_sprite.SetPosition(m_position);
}

void Entity::SetupAnimation(float frameW, float frameH)
{
	m_sprite.m_srcRect = { 0.0f, 0.0f, frameW, frameH };
	m_anim.frameWidth = frameW;
	m_anim.frameHeight = frameH;
}

void Entity::Update(float deltaTime)
{
	m_anim.UpdateAnimation(deltaTime, m_sprite.m_srcRect);
	m_sprite.SetPosition(m_position);
}

void Entity::Draw(SDL_Renderer* renderer) const
{
	m_sprite.Draw(renderer, m_flip);
}

void Entity::Move(Vector2 direction, float deltaTime)
{
	m_position = m_position + direction * (m_speed * deltaTime);
}

void Entity::TakeDamage(int damage)
{
	m_currentHealth -= damage;
	if (m_currentHealth < 0) {
		m_currentHealth = 0;
	}
	PlayDamagedAnim();
}

bool Entity::Intersects(const Entity& other) const
{
	float distance = (m_position - other.m_position).Length();
	return distance <= (m_radius + other.m_radius);
}
