#include "Obstacle.h"

Obstacle::Obstacle(SDL_Renderer* renderer, const Config& config, Vector2 position, Vector2 size)
	: Entity(
		renderer,
		config.GetString("OBSTACLE_SPRITE_PATH", "").c_str(),
		position,
		size,
		config.GetFloat("OBSTACLE_SPEED", 200.0f),
		config.GetInt("OBSTACLE_HEALTH", 1),
		size.x * 0.5f
	),
	m_spinSpeed(config.GetFloat("OBSTACLE_SPIN_SPEED", 90.0f)),
	m_contactDamage(config.GetInt("OBSTACLE_DAMAGE", 1))
{
	SetupAnimation(64.0f, 64.0f);
	m_anim.PlayAnimation(0, 1, 0.1f, true);
}

void Obstacle::Update(float deltaTime)
{
	// Déplace l'obstacle vers la gauche et place son image à la nouvelle position.
	if (!IsDead()) {
		Move({ -1.0f, 0.0f }, deltaTime);
		m_sprite.SetPosition(GetPosition());

		// Calcule la rotation de cette image à partir du temps écoulé.
		m_angle += m_spinSpeed * deltaTime;
	}
	Entity::Update(deltaTime);
}

void Obstacle::Draw(SDL_Renderer* renderer) const
{
	// Affiche l'image entière et la fait tourner autour de son centre.
	SDL_RenderTextureRotated(renderer, m_sprite.m_sprite, &m_sprite.m_srcRect, &m_sprite.m_dstRect, m_angle, nullptr, SDL_FLIP_NONE);
}

void Obstacle::TakeDamage(int damage) {
	m_currentHealth -= damage;
	if (m_currentHealth <= 0) {
		m_currentHealth = 0;
		m_anim.PlayAnimation(2, 10, 0.07f, false);
	}
	else {
		m_anim.PlayAnimation(1, 4, 0.06f, false);
	}
}