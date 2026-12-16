#include "KamikazeEnemy.h"

KamikazeEnemy::KamikazeEnemy(SDL_Renderer* renderer, const Config& config, Vector2 pos, float screenHeight)
	: Enemy(
		renderer,
		config.GetString("KAMIKAZE_SPRITE_PATH", "").c_str(),
		pos,
		{
			screenHeight * config.GetFloat("KAMIKAZE_HEIGHT_RATIO", 0.06f) * (96.0f / 48.0f),
			screenHeight * config.GetFloat("KAMIKAZE_HEIGHT_RATIO", 0.06f)
		},
		config.GetFloat("KAMIKAZE_SPEED", 350.f),
		config.GetInt("KAMIKAZE_HEALTH", 1),
		screenHeight * config.GetFloat("KAMIKAZE_HEIGHT_RATIO", 0.06f) * 0.5f,
		config.GetInt("KAMIKAZE_DAMAGE", 1)
	)
{
	SetupAnimation(96.0f, 48.0f);
	PlaySpawnAnim();
	m_hitboxLeft = config.GetFloat("KAMIKAZE_HITBOX_LEFT", 0.0f);
	m_hitboxRight = config.GetFloat("KAMIKAZE_HITBOX_RIGHT", 30.0f);
	m_hitboxTop = config.GetFloat("KAMIKAZE_HITBOX_TOP", 5.0f);
	m_hitboxBottom = config.GetFloat("KAMIKAZE_HITBOX_BOTTOM", 5.0f);
}

void KamikazeEnemy::Update(float deltaTime, Vector2 playerPos)
{
	if (!IsDead()) {
		Vector2 direction = (playerPos - m_position).Normalized();
		Move(direction, deltaTime);
		if (!GetIsAnimationDamagePlaying() && !GetIsAnimationSpawnPlaying()) {
			PlayMoveAnim();
		}
	}
	Entity::Update(deltaTime);
}

Projectile* KamikazeEnemy::TryShoot(SDL_Renderer* renderer)
{
	return nullptr;
}
