#include "player.h"
#include "InputManager.h"
#include <algorithm>

Player::Player(SDL_Renderer* renderer, const Config& config, Vector2 startPos, float screenHeight)
	: Entity(
		renderer,
		config.GetString("PLAYER_SPRITE_PATH", "").c_str(),
		startPos,
		{
			screenHeight * config.GetFloat("PLAYER_HEIGHT_RATIO", 0.08f) * (96.0f / 48.0f),
			screenHeight * config.GetFloat("PLAYER_HEIGHT_RATIO", 0.08f)
		},
		config.GetFloat("PLAYER_SPEED", 600.0f),
		config.GetInt("PLAYER_HEALTH", 100),
		screenHeight* config.GetFloat("PLAYER_HEIGHT_RATIO", 0.08f) * 0.5f
	),
	m_shootCooldown(config.GetFloat("PLAYER_SHOOT_COOLDOWN", 0.2f)),
	m_projectilePath(config.GetString("PLAYER_PROJECTILE_1", "")),
	m_projectileSpeed(config.GetFloat("PLAYER_PROJECTILE_1_SPEED", 900.0f)),
	m_projectileDamage(config.GetInt("PLAYER_PROJECTILE_1_DAMAGE", 10)),
	m_projectileSize({ config.GetFloat("PLAYER_PROJECTILE_1_SIZE", 24.0f), config.GetFloat("PLAYER_PROJECTILE_1_SIZE", 24.0f) })
{
	m_sprite.m_srcRect = { 0.0f, 0.0f, 96.0f, 48.0f };
	m_anim.frameWidth = 96.0f;
	m_anim.frameHeight = 48.0f;
	if (event == Event::nothing ) { PlayIdleAnim(); }
}

void Player::Input(float screenWidth, float screenHeight, float deltaTime) {
	InputManager& input = InputManager::Instance();
	Vector2 direction = { 0.0f, 0.0f };

	if (input.IsKeyDown(SDL_SCANCODE_W)) { direction.y -= 1.0f; }
	if (input.IsKeyDown(SDL_SCANCODE_S)) { direction.y += 1.0f; }
	if (input.IsKeyDown(SDL_SCANCODE_A)) { direction.x -= 1.0f; }
	if (input.IsKeyDown(SDL_SCANCODE_D)) { direction.x += 1.0f; }

	bool isMoving = (direction.x != 0.0f || direction.y != 0.0f);
	if (isMoving) {
		Move(direction.Normalized(), deltaTime);
		m_position.x = std::clamp(m_position.x, m_radius, screenWidth - m_radius);
		m_position.y = std::clamp(m_position.y, m_radius, screenHeight - m_radius);
		if (event == Event::nothing) { PlayMoveAnim(); }
	}
	else {
		if (event == Event::nothing) { PlayIdleAnim(); }
	}
}

void Player::Update(float deltaTime) {
	if (m_shootTimer > 0.0f) {
		m_shootTimer = std::max(0.0f, m_shootTimer - deltaTime);
	}
	Entity::Update(deltaTime);
}

Projectile* Player::TryShoot(SDL_Renderer* renderer) {
	if (m_shootTimer > 0.0f) {
		return nullptr;
	}

	m_shootTimer = m_shootCooldown;

	Vector2 spawnPos = {
		m_position.x + m_size.x,
		m_position.y + m_size.x * 0.29f
	};

	return new Projectile(
		renderer,
		m_projectilePath.c_str(),
		spawnPos,
		Vector2{ 1.0f, 0.0f },
		m_projectileSpeed,
		m_projectileDamage,
		m_projectileSize,
		true
	);
}