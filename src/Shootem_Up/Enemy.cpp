#include "Enemy.h"

Enemy::Enemy(SDL_Renderer* renderer, const Config& config, Vector2 position, float stopX, float screenHeight)
	: Entity(
		renderer,
		config.GetString("ENEMY_SPRITE_PATH", "").c_str(),
		position,
		{
			screenHeight * config.GetFloat("ENEMY_HEIGHT_RATIO", 0.07f) * (80.0f / 48.0f),
			screenHeight * config.GetFloat("ENEMY_HEIGHT_RATIO", 0.07f)
		},
		config.GetFloat("ENEMY_SPEED", 200.0f),
		config.GetInt("ENEMY_HEALTH", 30),
		screenHeight* config.GetFloat("ENEMY_HEIGHT_RATIO", 0.07f) * 0.5f
	),
	m_shootCooldown(config.GetFloat("ENEMY_SHOOT_COOLDOWN", 0.2f)),
	m_projectilePath(config.GetString("ENEMY_PROJECTILE_1", "")),
	m_projectileSpeed(config.GetFloat("ENEMY_PROJECTILE_1_SPEED", 900.0f)),
	m_projectileDamage(config.GetInt("ENEMY_PROJECTILE_1_DAMAGE", 10)),
	m_projectileSize({ config.GetFloat("ENEMY_PROJECTILE_1_SIZE", 24.0f), config.GetFloat("ENEMY_PROJECTILE_1_SIZE", 24.0f) }),
	m_stopX(stopX)
{
	m_sprite.m_srcRect = { 0.0f, 0.0f, 80.0f, 48.0f };
	m_anim.frameWidth = 80.0f;
	m_anim.frameHeight = 48.0f;
	m_anim.Play(0, 4, 0.12f);
	m_flip = SDL_FLIP_HORIZONTAL;
}

Enemy::Enemy(SDL_Renderer* renderer, const char* spritePath, Vector2 position, Vector2 size, float speed, int health, float radius, int contactDamage)
	: Entity(
		renderer,
		spritePath,
		position,
		size,
		speed,
		health,
		radius
	),
	m_contactDamage(contactDamage)
{
	m_flip = SDL_FLIP_HORIZONTAL;
}

void Enemy::Update(float deltaTime, Vector2 playerPos) {
	if (m_position.x > m_stopX) {
		Move({ -1.0f, 0.0f }, deltaTime);
		if (m_position.x < m_stopX) {
			m_position.x = m_stopX;
		}
	}

	if (m_shootTimer > 0.0f) {
		m_shootTimer = std::max(0.0f, m_shootTimer - deltaTime);
	}
	Entity::Update(deltaTime);
}

std::unique_ptr<Projectile> Enemy::TryShoot(SDL_Renderer* renderer) {
	if (m_position.x > m_stopX) {
		return nullptr;
	}

	if (m_shootTimer > 0.0f) {
		return nullptr;
	}

	m_shootTimer = m_shootCooldown;

	Vector2 spawnPos = {
		m_position.x - m_size.x * 0.45f,
		m_position.y
	};

	return std::make_unique<Projectile>(
		renderer,
		m_projectilePath.c_str(),
		spawnPos,
		Vector2{ -1.0f, 0.0f },
		m_projectileSpeed,
		m_projectileDamage,
		m_projectileSize,
		false
	);
}