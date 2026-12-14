#include "Obstacle.h"

Obstacle::Obstacle(SDL_Renderer* renderer, const Config& config, Vector2 position, Vector2 size)
	: Entity(
		renderer,
		config.GetString("OBSTACLE_SPRITE_PATH",
			"../../res/Shootem_Up/SciFiStarships/frames/kit/obstacles/ast_rock_m/idle/00.png").c_str(),
		position,
		size,
		config.GetFloat("OBSTACLE_SPEED", 200.0f),
		config.GetInt("OBSTACLE_HEALTH", 1),
		size.x * 0.5f
	),
	m_spinSpeed(config.GetFloat("OBSTACLE_SPIN_SPEED", 90.0f)),
	m_contactDamage(config.GetInt("OBSTACLE_DAMAGE", 1))
{
}

void Obstacle::Update(float deltaTime)
{
	// Déplace l'obstacle vers la gauche et place son image à la nouvelle position.
	Move({ -1.0f, 0.0f }, deltaTime);
	m_sprite.SetPosition(GetPosition());

	// Calcule la rotation de cette image à partir du temps écoulé.
	m_angle += m_spinSpeed * deltaTime;
}

void Obstacle::Draw(SDL_Renderer* renderer) const
{
	if (!m_sprite.m_sprite) {
		return;
	}

	// Affiche l'image entière et la fait tourner autour de son centre.
	SDL_RenderTextureRotated(renderer, m_sprite.m_sprite, nullptr,
		&m_sprite.m_dstRect, m_angle, nullptr, SDL_FLIP_NONE);
}
