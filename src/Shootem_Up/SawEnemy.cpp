#include "SawEnemy.h"

SawEnemy::SawEnemy(SDL_Renderer* renderer, const Config& config, Vector2 pos, float screenHeight)
	: Enemy(
	renderer,
	config.GetString("SAWDRONE_SPRITE_PATH ", "").c_str(),
	pos,
	{
		screenHeight * config.GetFloat("SAWDRONE_HEIGHT_RATIO", 0.06f) * (96.0f / 48.0f),
		screenHeight * config.GetFloat("SAWDRONE_HEIGHT_RATIO", 0.06f)
	},
	config.GetFloat("KAMIKAZE_SPEED", 350.f),
	config.GetInt("SAWDRONE_HEALTH", 1),
	screenHeight* config.GetFloat("KAMIKAZE_HEIGHT_RATIO", 0.06f) * 0.5f,
	config.GetInt("KAMIKAZE_DAMAGE", 1)
)
{
	SetupAnimation(96.0f, 48.0f);
	PlaySpawnAnim();
	m_hitboxLeft = config.GetFloat("SAWDRONE_HITBOX_LEFT", 0.0f);
	m_hitboxRight = config.GetFloat("SAWDRONE_HITBOX_RIGHT", 30.0f);
	m_hitboxTop = config.GetFloat("SAWDRONE_HITBOX_TOP", 5.0f);
	m_hitboxBottom = config.GetFloat("SAWDRONE_HITBOX_BOTTOM", 5.0f);
}

void SawEnemy::Update(float deltaTime, Vector2 playerPos)
{
	Entity::Update(deltaTime);
}

Projectile* SawEnemy::TryShoot(SDL_Renderer* renderer)
{
	return nullptr;
}


