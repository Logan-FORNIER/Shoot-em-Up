#include "Boss.h"

Boss::Boss(SDL_Renderer* renderer, const Config& config, Vector2 position, float screenWidth, float screenHeight)
	: Enemy(
		renderer,
		config.GetString("BOSS_SPRITE_PATH", "").c_str(),
		position,
		{
			screenHeight * config.GetFloat("BOSS_HEIGHT_RATIO", 0.07f) * (320.0f / 112.0f),
			screenHeight * config.GetFloat("BOSS_HEIGHT_RATIO", 0.07f)
		},
		config.GetFloat("BOSS_SPEED", 200.0f),
		config.GetInt("BOSS_HEALTH", 1),
		screenHeight* config.GetFloat("BOSS_HEIGHT_RATIO", 0.07f) * 0.5f,
		config.GetInt("BOSS_DAMAGE", 1)
	),
	m_stopX(screenWidth * 0.60f),
	m_shootCooldown(config.GetFloat("BOSS_SHOOT_COOLDOWN", 2.0f)),
	m_projectilePath(config.GetString("BOSS_PROJECTILE_1", "../../res/Shootem_Up/SciFiStarships/starships/iron_marauders/boss/leviathan/weapon/leviathan_weapon_side.png")),
	m_projectileSpeed(config.GetFloat("BOSS_PROJECTILE_1_SPEED", 700.0f)),
	m_projectileDamage(config.GetInt("BOSS_PROJECTILE_1_DAMAGE", 1)),
	m_projectileSize({ screenHeight * config.GetFloat("BOSS_PROJECTILE_1_SIZE", 0.14f), screenHeight * config.GetFloat("BOSS_PROJECTILE_1_SIZE", 0.14f) }),

	m_projectileDiagonalPath(config.GetString("BOSS_DIAGONAL_PROJECTILE_PATH", "")),
	m_projectileDiagonalSpeed(config.GetFloat("BOSS_DIAGONAL_PROJECTILE_SPEED", 900.f)),
	m_projectileDiagonalDamage(config.GetInt("BOSS_DIAGONAL_PROJECTILE_DAMAGE", 1)),
	m_projectileDiagonalSize({ screenHeight * config.GetFloat("BOSS_DIAGONAL_PROJECTILE_SIZE", 0.06f), screenHeight * config.GetFloat("BOSS_DIAGONAL_PROJECTILE_SIZE", 0.06f) })
{
	SetupAnimation(320.0f, 112.0f);
	PlaySpawnAnim();
	m_hitboxLeft = config.GetFloat("BOSS_HITBOX_LEFT", 0.0f);
	m_hitboxRight = config.GetFloat("BOSS_HITBOX_RIGHT", 0.0f);
	m_hitboxTop = config.GetFloat("BOSS_HITBOX_TOP", 0.0f);
	m_hitboxBottom = config.GetFloat("BOSS_HITBOX_BOTTOM", 0.0f);

	m_ChargedShootHitBoxLeft = config.GetFloat("BOSS_PROJECTILE_1_HITBOX_LEFT", 0.0f);
	m_ChargedShootHitBoxRight = config.GetFloat("BOSS_PROJECTILE_1_HITBOX_RIGHT", 0.0f);
	m_ChargedShootHitBoxTop = config.GetFloat("BOSS_PROJECTILE_1_HITBOX_TOP", 0.0f);
	m_ChargedShootHitBoxBottom = config.GetFloat("BOSS_PROJECTILE_1_HITBOX_BOTTOM", 0.0f);

	m_DiagonalHitBoxLeft = config.GetFloat("BOSS_DIAGONAL_PROJECTILE_HITBOX_LEFT", 0.0f);
	m_DiagonalHitBoxRight = config.GetFloat("BOSS_DIAGONAL_PROJECTILE_HITBOX_RIGHT", 0.0f);
	m_DiagonalHitBoxTop = config.GetFloat("BOSS_DIAGONAL_PROJECTILE_HITBOX_TOP", 0.0f);
	m_DiagonalHitBoxBottom = config.GetFloat("BOSS_DIAGONAL_PROJECTILE_HITBOX_BOTTOM", 0.0f);

	m_chargeSprite = new Sprite(renderer, m_projectilePath.c_str(), m_projectileSize);
	m_chargeSprite->m_srcRect = { 0.0f, 0.0f, 48.0f, 48.0f };
	m_chargeAnim.frameWidth = 48.0f;
	m_chargeAnim.frameHeight = 48.0f;
}

void Boss::Update(float deltaTime, Vector2 playerPos)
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

		if (m_shootTimer <= 0.0f && !isCharging && !isShoot) {
			isCharging = true;
			m_chargeAnim.PlayAnimation(2, 8, 0.07f, false);
		}
		else if (isCharging) {
			m_chargeAnim.UpdateAnimation(deltaTime, m_chargeSprite->m_srcRect);
			if (!m_chargeAnim.isAnimationPlaying) {
				isCharging = false;
				isShoot = true;
			}
		}

	}
	Entity::Update(deltaTime);
}

Projectile* Boss::TryShoot(SDL_Renderer* renderer)
{
	if (m_position.x > m_stopX) {
		return nullptr;
	}

	if (m_shootTimer > 0.0f) {
		return nullptr;
	}

	if (!isShoot) {
		return nullptr;
	}

	isShoot = false;
	isShootArc = true;

	m_shootTimer = m_shootCooldown;

	Vector2 spawnPos;
	spawnPos.x = m_position.x - m_projectileSize.x * 0.5f;
	spawnPos.y = m_position.y + m_size.y * 0.5f - m_projectileSize.y * 0.5f;

	Vector2 direction = { -1.0f, 0.0f };
	bool isFromPlayer = false;
	Vector2 animeSize = { 48.0f, 48.0f };
	int animRow = 1;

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

	proj->SetHitbox(m_ChargedShootHitBoxLeft, m_ChargedShootHitBoxRight, m_ChargedShootHitBoxTop, m_ChargedShootHitBoxBottom);

	return proj;
}

void Boss::Draw(SDL_Renderer* renderer) const
{
	Entity::Draw(renderer);
	if (!IsDead() && isCharging && m_chargeSprite) {
		m_chargeSprite->SetPosition({
			m_position.x - m_projectileSize.x * 0.5f,
			m_position.y + m_size.y * 0.5f - m_projectileSize.y * 0.5f
			});
		m_chargeSprite->Draw(renderer, SDL_FLIP_HORIZONTAL);
	}
}

void Boss::TryShootArc(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles) {
	if (m_position.x > m_stopX) {
		return;
	}

	if (isShootArc == false) {
		return;
	}

	isShootArc = false;

	Vector2 bulletSize = m_projectileSize * 0.5;

	Vector2 spawnPos;
	spawnPos.x = m_position.x - bulletSize.x * 0.5f;
	spawnPos.y = m_position.y + m_size.y * 0.5f - bulletSize.y * 0.5f;

	bool isFromPlayer = false;
	Vector2 diagonalAnimeSize = { 32.0f, 32.0f };
	int diagonalAnimRow = 0;

	Vector2 diagonalUpLeft = { -1.0f, -0.5f };
	Vector2 diagonalDownLeft = { -1.0f, 0.5f };

	Projectile* diagonalProjUp = new Projectile(
		renderer,
		m_projectileDiagonalPath.c_str(),
		spawnPos,
		diagonalUpLeft,
		m_projectileDiagonalSpeed,
		m_projectileDamage,
		m_projectileDiagonalSize,
		isFromPlayer,
		diagonalAnimeSize,
		diagonalAnimRow
	);

	diagonalProjUp->SetHitbox(m_DiagonalHitBoxLeft, m_DiagonalHitBoxRight, m_DiagonalHitBoxTop, m_DiagonalHitBoxBottom);

	projectiles.push_back(diagonalProjUp);

	Projectile* diagonalProjDown = new Projectile(
		renderer,
		m_projectileDiagonalPath.c_str(),
		spawnPos,
		diagonalDownLeft,
		m_projectileDiagonalSpeed,
		m_projectileDamage,
		m_projectileDiagonalSize,
		isFromPlayer,
		diagonalAnimeSize,
		diagonalAnimRow
	);

	diagonalProjDown->SetHitbox(m_DiagonalHitBoxLeft, m_DiagonalHitBoxRight, m_DiagonalHitBoxTop, m_DiagonalHitBoxBottom);

	projectiles.push_back(diagonalProjDown);
}