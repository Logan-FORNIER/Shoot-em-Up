#include "player.h"
#include "InputManager.h"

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
		config.GetInt("PLAYER_HEALTH", 3),
		screenHeight * config.GetFloat("PLAYER_HEIGHT_RATIO", 0.08f) * 0.5f
	),
	m_shootCooldown(config.GetFloat("PLAYER_SHOOT_COOLDOWN", 0.2f)),
	m_homingShotCooldown(config.GetFloat("PLAYER_HOMINGSHOT_COOLDOWN ", 3.0f)),
	m_projectilePath(config.GetString("PLAYER_PROJECTILE_1", "")),
	m_homingSpritePath(config.GetString("PLAYER_HOMING_SPRITE_PATH", m_projectilePath)),
	m_projectileSpeed(config.GetFloat("PLAYER_PROJECTILE_1_SPEED", 900.0f)),
	m_projectileDamage(config.GetInt("PLAYER_PROJECTILE_1_DAMAGE", 10)),
	m_projectileSize({ config.GetFloat("PLAYER_PROJECTILE_1_SIZE", 24.0f), config.GetFloat("PLAYER_PROJECTILE_1_SIZE", 24.0f) }),
	m_projHitBoxLeft(config.GetFloat("PLAYER_PROJECTILE_1_HITBOX_LEFT", 0.38f)),
	m_projHitBoxRight(config.GetFloat("PLAYER_PROJECTILE_1_HITBOX_RIGHT", 0.38f)),
	m_projHitBoxTop(config.GetFloat("PLAYER_PROJECTILE_1_HITBOX_TOP", 0.38f)),
	m_projHitBoxBottom(config.GetFloat("PLAYER_PROJECTILE_1_HITBOX_BOTTOM", 0.38f))
{
	SetupAnimation(96.0f, 48.0f);
	PlaySpawnAnim();
	m_hitboxLeft = config.GetFloat("PLAYER_HITBOX_LEFT", 40.0f);
	m_hitboxRight = config.GetFloat("PLAYER_HITBOX_RIGHT", 5.0f);
	m_hitboxTop = config.GetFloat("PLAYER_HITBOX_TOP", 65.0f);
	m_hitboxBottom = config.GetFloat("PLAYER_HITBOX_BOTTOM", 65.0f);
}

void Player::Input(float screenWidth, float screenHeight, float deltaTime)
{
	InputManager& input = InputManager::Instance();
	Vector2 direction = { 0.0f, 0.0f };

	if (input.IsKeyDown(SDL_SCANCODE_W)) { direction.y -= 1.0f; }
	if (input.IsKeyDown(SDL_SCANCODE_S)) { direction.y += 1.0f; }
	if (input.IsKeyDown(SDL_SCANCODE_A)) { direction.x -= 1.0f; }
	if (input.IsKeyDown(SDL_SCANCODE_D)) { direction.x += 1.0f; }

	bool isMoving = (direction.x != 0.0f || direction.y != 0.0f);
	if (isMoving) {
		Move(direction.Normalized(), deltaTime);

		if (m_position.x < 0.0f) { m_position.x = 0.0f; }
		if (m_position.x > screenWidth - m_size.x) { m_position.x = screenWidth - m_size.x; }
		if (m_position.y < 0.0f) { m_position.y = 0.0f; }
		if (m_position.y > screenHeight - m_size.y) { m_position.y = screenHeight - m_size.y; }

		if (!GetIsAnimationDamagePlaying() && !GetIsAnimationSpawnPlaying()) {
			PlayMoveAnim();
		}
	}
	else {
		if (!GetIsAnimationDamagePlaying() && !GetIsAnimationSpawnPlaying()) {
			PlayIdleAnim();
		}
	}
}

void Player::Update(float deltaTime)
{
	if (m_shootTimer > 0.0f) {
		m_shootTimer -= deltaTime;
		if (m_shootTimer < 0.0f) { m_shootTimer = 0.0f; }
	}
	if (m_homingShotTimer > 0.0f) {
		m_homingShotTimer -= deltaTime;
		if (m_homingShotTimer < 0.0f) { m_homingShotTimer = 0.0f; }
	}


	if (m_invincibleTimer > 0.0f) {
		m_invincibleTimer -= deltaTime;
		if (m_invincibleTimer < 0.0f) 
		{ 
			m_invincibleTimer = 0.0f; 
			m_invincible = false;
		}
	}

	Entity::Update(deltaTime);
}

Projectile* Player::TryShoot(SDL_Renderer* renderer)
{
	if (m_shootTimer > 0.0f) {
		return nullptr;
	}

	m_shootTimer = m_shootCooldown;

	Vector2 spawnPos;
	spawnPos.x = m_position.x + (m_size.x * 0.50f);
	spawnPos.y = m_position.y + (m_size.y * 0.50f) - (m_projectileSize.y * 0.5f);

	Vector2 direction = { 1.0f, 0.0f };
	bool isFromPlayer = true;
	Vector2 animeSize = { 48.0f, 48.0f };
	int animRow = 0;

	Projectile* proj = new Projectile(
		renderer,
		m_projectilePath.c_str(),
		spawnPos,
		direction,
		m_projectileSpeed,
		m_projectileDamage,
		m_projectileSize,
		isFromPlayer,
		animeSize,
		animRow
	);

	proj->SetHitbox(m_projHitBoxLeft, m_projHitBoxRight, m_projHitBoxTop, m_projHitBoxBottom);

	return proj;
}

HomingProjectile* Player::TryShootHoming(SDL_Renderer* renderer) //meme chose mais pour Homing
{
	if (m_homingShotTimer > 0.0f) {
		return nullptr;
	}

	m_homingShotTimer = m_homingShotCooldown;

	Vector2 spawnPos;
	spawnPos.x = m_position.x + (m_size.x * 0.50f);
	spawnPos.y = m_position.y + (m_size.y * 0.50f) - (m_projectileSize.y * 0.5f);

	Vector2 direction = { 1.0f, 0.0f };
	bool isFromPlayer = true;
	Vector2 animeSize = { 48.0f, 48.0f };
	int animRow = 0;

	HomingProjectile* hProj = new HomingProjectile(
		renderer,
		m_homingSpritePath.c_str(),
		spawnPos,
		direction,
		m_projectileSpeed,
		m_projectileDamage,
		m_projectileSize,
		isFromPlayer,
		animeSize,
		animRow
	);

	hProj->SetHitbox(m_projHitBoxLeft, m_projHitBoxRight, m_projHitBoxTop, m_projHitBoxBottom);

	return hProj;
}

void Player::TakeDamage(int damage) {
	if (m_invincible == true) {
		return;
	}
	else {
		Entity::TakeDamage(damage);
	}

	if (!IsDead()) {
		m_invincible = true;
		m_invincibleTimer = m_invincibleDuration;
	}
}