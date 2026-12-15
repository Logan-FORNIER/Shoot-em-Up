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

	SDL_FRect hitbox = GetHitbox();
	SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
	SDL_RenderRect(renderer, &hitbox);
}

void Entity::Move(Vector2 direction, float deltaTime)
{
	m_position = m_position + direction * (m_speed * deltaTime);
}

bool Entity::IsOutOfScreen(float width, float height) const
{
	constexpr float margin = 50.0f;
	return m_position.x < -margin || m_position.x > width + margin ||
		m_position.y < -margin || m_position.y > height + margin;
}

void Entity::TakeDamage(int damage)
{
	m_currentHealth -= damage;
	if (m_currentHealth <= 0) {
		PlayDeathAnim();
		m_currentHealth = 0;
	}
	else {
		PlayDamagedAnim();
	}
}

SDL_FRect Entity::GetHitbox() const
{
	SDL_FRect hitbox;
	hitbox.x = m_position.x + (m_size.x * m_hitboxLeft);
	hitbox.y = m_position.y + (m_size.y * m_hitboxTop);
	hitbox.w = m_size.x * (1.0f - m_hitboxLeft - m_hitboxRight);
	hitbox.h = m_size.y * (1.0f - m_hitboxTop - m_hitboxBottom);

	return hitbox;
}

bool Entity::Intersects(const Entity& other) const
{
	SDL_FRect hitboxA = GetHitbox();
	SDL_FRect hitboxB = other.GetHitbox();

	bool intersectX = hitboxA.x < hitboxB.x + hitboxB.w && hitboxA.x + hitboxA.w > hitboxB.x;
	bool intersectY = hitboxA.y < hitboxB.y + hitboxB.h && hitboxA.y + hitboxA.h > hitboxB.y;

	if (intersectX && intersectY) {
		return true;
	}
	return false;
}

bool Entity::GetIsAnimationPlaying() {
	if (m_anim.isAnimationPlaying) {
		return true;
	}
	else {
		return false;
	}
}

bool Entity::GetIsAnimationDamagePlaying() {
	if (m_anim.isAnimationPlaying && m_anim.row == 2) {
		return true;
	}
	else {
		return false;
	}
}

bool Entity::GetIsAnimationSpawnPlaying() {
	if (m_anim.isAnimationPlaying && m_anim.row == 4) {
		return true;
	}
	else {
		return false;
	}
}