#include "Obstacle.h"
#include <cmath>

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
	m_spinSpeed(config.GetFloat("OBSTACLE_SPIN_SPEED", 90.0f))
{
}

void Obstacle::Update(float deltaTime)
{
	Move({ -1.0f, 0.0f }, deltaTime);
	m_sprite.SetPosition(GetPosition());
	m_angle += m_spinSpeed * deltaTime;
}

void Obstacle::Draw(SDL_Renderer* renderer) const
{
	if (!m_sprite.m_sprite) {
		return;
	}

	SDL_RenderTextureRotated(renderer, m_sprite.m_sprite, nullptr,
		&m_sprite.m_dstRect, m_angle, nullptr, SDL_FLIP_NONE);
}

bool Obstacle::IsOffScreen() const
{
	const Vector2 size = GetSize();
	const float centerX = GetPosition().x + size.x * 0.5f;
	const float halfDiagonal = std::hypot(size.x, size.y) * 0.5f;
	return centerX + halfDiagonal <= 0.0f;
}
