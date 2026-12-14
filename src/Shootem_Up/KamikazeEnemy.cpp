#include "KamikazeEnemy.h"

KamikazeEnemy::KamikazeEnemy(SDL_Renderer* renderer, const Config& config, Vector2 pos, float screenHeight)
	: Enemy(
		renderer,
		config.GetString("KAMIKAZE_SPRITE_PATH", "").c_str(),
		pos,
		{
			screenHeight * config.GetFloat("KAMIKAZE_HEIGHT_RATIO", 0.06f) * (80.0f / 48.0f),
			screenHeight * config.GetFloat("KAMIKAZE_HEIGHT_RATIO", 0.06f)
		},
		config.GetFloat("KAMIKAZE_SPEED", 350.f),
		config.GetInt("KAMIKAZE_HEALTH", 20),
		screenHeight* config.GetFloat("KAMIKAZE_HEIGHT_RATIO", 0.06f) * 0.5f,
		config.GetInt("KAMIKAZE_DAMAGE", 40)
	)
{
	m_sprite.m_srcRect = { 0.0f, 0.0f, 80.0f, 48.0f };
	m_anim.frameWidth = 80.0f;
	m_anim.frameHeight = 48.0f;
	m_anim.Play(1, 4, 0.08f);
}

void KamikazeEnemy::Update(float deltaTime, Vector2 playerPos) {
	Vector2 direction = (playerPos - m_position).Normalized();
	Move(direction, deltaTime);
	Entity::Update(deltaTime);
}

std::unique_ptr<Projectile> KamikazeEnemy::TryShoot(SDL_Renderer* renderer) {
	return nullptr;
}