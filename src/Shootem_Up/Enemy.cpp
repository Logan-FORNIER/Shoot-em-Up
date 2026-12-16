#include "Enemy.h"

Enemy::Enemy(SDL_Renderer* renderer, const Config& config, Vector2 position, float screenWidth, float screenHeight)
	: Entity(
		renderer,
		config.GetString("ENEMY_SPRITE_PATH", "").c_str(),
		position,
		{
			screenHeight * config.GetFloat("ENEMY_HEIGHT_RATIO", 0.07f) * (80.0f / 48.0f),
			screenHeight * config.GetFloat("ENEMY_HEIGHT_RATIO", 0.07f)
		},
		config.GetFloat("ENEMY_SPEED", 200.0f),
		config.GetInt("ENEMY_HEALTH", 1),
		screenHeight * config.GetFloat("ENEMY_HEIGHT_RATIO", 0.07f) * 0.5f
	),
	m_shootCooldown(config.GetFloat("ENEMY_SHOOT_COOLDOWN", 0.2f)),
	// Le tireur s'arrête aux trois quarts de la largeur de l'écran.
	m_stopX(screenWidth * 0.75f),
	m_projectilePath(config.GetString("ENEMY_PROJECTILE_1", "")),
	m_projectileSpeed(config.GetFloat("ENEMY_PROJECTILE_1_SPEED", 900.0f)),
	m_projectileDamage(config.GetInt("ENEMY_PROJECTILE_1_DAMAGE", 10)),
	m_projectileSize({ config.GetFloat("ENEMY_PROJECTILE_1_SIZE", 24.0f), config.GetFloat("ENEMY_PROJECTILE_1_SIZE", 24.0f) }),
	m_projHitBoxLeft(config.GetFloat("ENEMY_PROJECTILE_1_HITBOX_LEFT", 0.38f)),
	m_projHitBoxRight(config.GetFloat("ENEMY_PROJECTILE_1_HITBOX_RIGHT", 0.38f)),
	m_projHitBoxTop(config.GetFloat("ENEMY_PROJECTILE_1_HITBOX_TOP", 0.38f)),
	m_projHitBoxBottom(config.GetFloat("ENEMY_PROJECTILE_1_HITBOX_BOTTOM", 0.38f))
{
	SetupAnimation(80.0f, 48.0f);
	PlaySpawnAnim();
	m_flip = SDL_FLIP_HORIZONTAL;
	m_hitboxLeft = config.GetFloat("ENEMY_HITBOX_LEFT", 0.0f);
	m_hitboxRight = config.GetFloat("ENEMY_HITBOX_RIGHT", 30.0f);
	m_hitboxTop = config.GetFloat("ENEMY_HITBOX_TOP", 15.0f);
	m_hitboxBottom = config.GetFloat("ENEMY_HITBOX_BOTTOM", 15.0f);
}

Enemy::Enemy(SDL_Renderer* renderer, const char* spritePath, Vector2 position, Vector2 size, float speed, int health, float radius, int contactDamage)
	: Entity(renderer, spritePath, position, size, speed, health, radius),
	m_contactDamage(contactDamage)
{
	m_flip = SDL_FLIP_HORIZONTAL;
}

void Enemy::Update(float deltaTime, Vector2 playerPos)
{
	if (!IsDead()) {
		if (m_position.x > m_stopX) {
			Move({ -1.0f, 0.0f }, deltaTime);

			if (!GetIsAnimationDamagePlaying() && !GetIsAnimationSpawnPlaying()) {
				PlayMoveAnim();
			}
			if (m_position.x < m_stopX) {
				m_position.x = m_stopX;
			}
		}
		else {
			if (!GetIsAnimationDamagePlaying() && !GetIsAnimationSpawnPlaying()) {
				PlayIdleAnim();
			}
		}

		if (m_shootTimer > 0.0f) {
			m_shootTimer -= deltaTime;
			if (m_shootTimer < 0.0f) { m_shootTimer = 0.0f; }
		}

		
	}
	Entity::Update(deltaTime);
}

Projectile* Enemy::TryShoot(SDL_Renderer* renderer)
{
	if (m_position.x > m_stopX) {
		return nullptr;
	}

	if (m_shootTimer > 0.0f) {
		return nullptr;
	}

	m_shootTimer = m_shootCooldown;

	Vector2 spawnPos;
	spawnPos.x = m_position.x;
	spawnPos.y = m_position.y + 10;

	Vector2 direction = { -1.0f, 0.0f };
	bool isFromPlayer = false;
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

void Enemy::TryShootArc(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles) {
	return;
}

void Enemy::TryShootPhase2(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles)
{
	return;
}
