#include "Boss.h"

Boss::Boss(SDL_Renderer* renderer, const Config& config, Vector2 position,
	float screenWidth, float screenHeight, std::vector<Enemy*>& enemies)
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
	m_renderer(renderer),
	m_config(config),
	m_screenHeight(screenHeight),
	m_enemies(enemies),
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
	m_sawHeight = screenHeight * config.GetFloat("SAWDRONE_HEIGHT_RATIO", 0.06f);
	const float minBossY = m_sawHeight + SawSpawnGap;
	if (m_phase2TopY < minBossY) {
		m_phase2TopY = minBossY;
	}
	const float maxBossY = screenHeight - m_size.y - m_sawHeight - SawSpawnGap;
	if (m_phase2BottomY > maxBossY) {
		m_phase2BottomY = maxBossY;
	}
	m_phase2ShotDelay = config.GetFloat("BOSS_PHASE2_SHOT_DELAY", 0.15f);
	m_phase2Cooldown = config.GetFloat("BOSS_PHASE2_COOLDOWN", 4.0f);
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

Boss::~Boss() {
	delete m_chargeSprite;
	m_chargeSprite = nullptr;
}

void Boss::Update(float deltaTime, Vector2 playerPos)
{
	if (!IsDead()) {
		CheckPhaseAndChange();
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
			if (m_currentPhase == BossPhase::Phase2) {
				MovePhase2(deltaTime);

				if (!GetIsAnimationDamagePlaying() && !GetIsAnimationSpawnPlaying()) {
					PlayMoveAnim();
				}
			}
			else if (!GetIsAnimationDamagePlaying() && !GetIsAnimationSpawnPlaying()) {
				PlayIdleAnim();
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
					if (m_currentPhase == BossPhase::Phase2) {
						m_phase2TargetPosition = playerPos;
					}
				}
			}
		}
	}
	Entity::Update(deltaTime);
}


Projectile* Boss::TryShoot(SDL_Renderer* renderer)
{
	if (m_currentPhase != BossPhase::Phase1) {
		return nullptr;
	}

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
	if (m_currentPhase != BossPhase::Phase1) {
		return;
	}
	if (m_position.x > m_stopX) {
		return;
	}

	if (isShootArc == false) {
		return;
	}

	isShootArc = false;

	int count = 8;

	float stepDeg = 15.0f;
	float startDeg = -((count - 1) * stepDeg) / 2.0f;

	Vector2 spawnPos;
	spawnPos.x = m_position.x - m_projectileDiagonalSize.x * 0.5f;
	spawnPos.y = m_position.y + m_size.y * 0.5f - m_projectileDiagonalSize.y * 0.5f;

	bool isFromPlayer = false;
	Vector2 diagonalAnimeSize = { 32.0f, 32.0f };
	int diagonalAnimRow = 0;

	for (int i = 0; i < count; i++) {
		float angleDeg = startDeg + i * stepDeg;
		float angleRad = angleDeg * (SDL_PI_F / 180.0f);

		Vector2 dir = { -SDL_cosf(angleRad), SDL_sinf(angleRad) };

		Projectile* proj = new Projectile(renderer, m_projectileDiagonalPath.c_str(), spawnPos, dir, m_projectileDiagonalSpeed, m_projectileDiagonalDamage, m_projectileDiagonalSize, isFromPlayer, diagonalAnimeSize, diagonalAnimRow);

		proj->SetHitbox(m_DiagonalHitBoxLeft, m_DiagonalHitBoxRight, m_DiagonalHitBoxTop, m_DiagonalHitBoxBottom);

		projectiles.push_back(proj);
	}
}

void Boss::CheckPhaseAndChange()
{
	if (m_currentPhase == BossPhase::Phase1 && GetCurrentHealth() <= m_maxHealth / 2) {
		m_currentPhase = BossPhase::Phase2;
		isCharging = false;
		isShoot = false;
		isShootArc = false;
		m_phase2ShotsRemaining = 0;
		m_shootTimer = m_phase2Cooldown;
		SpawnEnemies();
	}
}


void Boss::TryShootPhase2(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles)
{
	if (m_currentPhase != BossPhase::Phase2) {
		return;
	}

	if (IsDead() || m_position.x > m_stopX || !isShoot || m_shootTimer > 0.0f) {
		return;
	}

	Vector2 spawnPos;
	spawnPos.x = m_position.x - m_projectileSize.x * 0.5f;
	spawnPos.y = m_position.y + m_size.y * 0.5f - m_projectileSize.y * 0.5f;

	if (m_phase2ShotsRemaining == 0) {
		m_phase2ShotsRemaining = 5;

		const float dx = m_phase2TargetPosition.x - spawnPos.x;
		const float dy = m_phase2TargetPosition.y - spawnPos.y;
		const float distance = SDL_sqrtf(dx * dx + dy * dy);

		m_phase2Direction = { -1.0f, 0.0f };
		if (distance > 0.0f) {
			m_phase2Direction = { dx / distance, dy / distance };
		}
	}

	bool isFromPlayer = false;
	Vector2 animeSize = { 48.0f, 48.0f };
	int animRow = 1;

	Projectile* proj = new Projectile(
		renderer,
		m_projectilePath.c_str(),
		spawnPos,
		m_phase2Direction,
		m_projectileSpeed,
		m_projectileDamage,
		m_projectileSize,
		isFromPlayer,
		animeSize,
		animRow
	);

	proj->SetHitbox(
		m_ChargedShootHitBoxLeft,
		m_ChargedShootHitBoxRight,
		m_ChargedShootHitBoxTop,
		m_ChargedShootHitBoxBottom
	);
	projectiles.push_back(proj);

	--m_phase2ShotsRemaining;
	if (m_phase2ShotsRemaining > 0) {
		m_shootTimer = m_phase2ShotDelay;
	}
	else {
		isShoot = false;
		m_shootTimer = m_phase2Cooldown;
	}
}

void Boss::MovePhase2(float deltaTime)
{
	// UpDown movement
	Move({ 0.0f, m_phase2DirectionY }, deltaTime);

	if (m_position.y >= m_phase2BottomY) {
		m_position.y = m_phase2BottomY;
		m_phase2DirectionY = -1.0f;
	}
	else if (m_position.y <= m_phase2TopY) {
		m_position.y = m_phase2TopY;
		m_phase2DirectionY = 1.0f;
	}
}

void Boss::SpawnEnemies()
{
	const float kamikazeHeight = m_screenHeight * m_config.GetFloat("KAMIKAZE_HEIGHT_RATIO", 0.06f);
	const Vector2 topKamikazePosition = { m_position.x, m_position.y - kamikazeHeight };
	const Vector2 bottomKamikazePosition = { m_position.x, m_position.y + m_size.y };
	m_enemies.push_back(new KamikazeEnemy(m_renderer, m_config, topKamikazePosition, m_screenHeight));
	m_enemies.push_back(new KamikazeEnemy(m_renderer, m_config, bottomKamikazePosition, m_screenHeight));

	const Vector2 topSawPosition = { m_stopX, m_phase2TopY - m_sawHeight - SawSpawnGap };
	const Vector2 bottomSawPosition = { m_stopX, m_phase2BottomY + m_size.y + SawSpawnGap };
	m_enemies.push_back(new SawEnemy(m_renderer, m_config, topSawPosition, m_screenHeight));
	m_enemies.push_back(new SawEnemy(m_renderer, m_config, bottomSawPosition, m_screenHeight));
}
