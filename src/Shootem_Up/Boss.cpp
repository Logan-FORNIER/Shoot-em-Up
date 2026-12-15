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
	m_stopX(screenWidth * 0.15f)
{
	SetupAnimation(320.0f, 112.0f);
	PlaySpawnAnim();
	m_hitboxLeft = config.GetFloat("BOSS_HITBOX_LEFT", 0.0f);
	m_hitboxRight = config.GetFloat("BOSS_HITBOX_RIGHT", 0.0f);
	m_hitboxTop = config.GetFloat("BOSS_HITBOX_TOP", 0.0f);
	m_hitboxBottom = config.GetFloat("BOSS_HITBOX_BOTTOM", 0.0f);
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
	}
	Entity::Update(deltaTime);
}

Projectile* Boss::TryShoot(SDL_Renderer* renderer)
{
	return nullptr;
}
