#include "Enemy.h"

Enemy::Enemy(SDL_Renderer* renderer, const Config& config, Vector2 position)
	: Entity(
		renderer,
		config.GetString("ENEMY_SPRITE_PATH", "").c_str(),
		position,
		{ config.GetFloat("ENEMY_WIDTH", 100.0f), config.GetFloat("ENEMY_HEIGHT", 60.0f) },
		0.0f,
		config.GetInt("ENEMY_HEALTH", 30),
		config.GetFloat("ENEMY_HITBOX_RADIUS", 25.0f)
	)
{
	m_sprite.m_srcRect = { 0.0f, 0.0f, 80.0f, 48.0f };
	m_anim.frameWidth = 80.0f;
	m_anim.frameHeight = 48.0f;
	m_anim.Play(0, 4, 0.12f);
}
