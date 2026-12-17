#include "SawEnemy.h"

SawEnemy::SawEnemy(SDL_Renderer* renderer, const Config& config, Vector2 pos, float screenHeight)
	: Enemy(
	renderer,
	config.GetString("SAWDRONE_SPRITE_PATH", "").c_str(),
	pos,
	{
		screenHeight * config.GetFloat("SAWDRONE_HEIGHT_RATIO", 0.06f) * (64.0f / 48.0f),
		screenHeight * config.GetFloat("SAWDRONE_HEIGHT_RATIO", 0.06f)
	},
	config.GetFloat("KAMIKAZE_SPEED", 350.f),
	config.GetInt("SAWDRONE_HEALTH", 1),
	screenHeight* config.GetFloat("KAMIKAZE_HEIGHT_RATIO", 0.06f) * 0.5f,
	config.GetInt("KAMIKAZE_DAMAGE", 1)
)
{
	SetupAnimation(64.0f, 48.0f);
    PlayIdleAnim();
	m_hitboxLeft = config.GetFloat("SAWDRONE_HITBOX_LEFT", 0.0f);
	m_hitboxRight = config.GetFloat("SAWDRONE_HITBOX_RIGHT", 30.0f);
	m_hitboxTop = config.GetFloat("SAWDRONE_HITBOX_TOP", 5.0f);
	m_hitboxBottom = config.GetFloat("SAWDRONE_HITBOX_BOTTOM", 5.0f);

	m_shootCooldown = config.GetFloat("SAWDRONE_SHOOT_COOLDOWN", 2.0f);
	m_shootTimer = m_shootCooldown;
	m_projectilePath = config.GetString("SAWDRONE_PROJECTILE_PATH", "");
	m_projectileSpeed = config.GetFloat("SAWDRONE_PROJECTILE_SPEED", 500.0f);
	m_projectileDamage = config.GetInt("SAWDRONE_PROJECTILE_DAMAGE", 1);

	const float shotSize = screenHeight * config.GetFloat("SAWDRONE_PROJECTILE_SIZE", 0.04f);
	m_projectileSize = { shotSize, shotSize };
}

void SawEnemy::Update(float deltaTime, Vector2 playerPos)
{

    if (!IsDead()) {
        if (!GetIsAnimationPlaying()) {
            PlayIdleAnim();
        }

        if (m_shootTimer > 0.0f) {
            m_shootTimer -= deltaTime;
        }

        if (m_shootTimer <= 0.0f) {
            m_target = playerPos;
        }
    }

    Entity::Update(deltaTime);
}

Projectile* SawEnemy::TryShoot(SDL_Renderer* renderer)
{
    if (IsDead() || m_shootTimer > 0.0f) {
        return nullptr;
    }

    Vector2 spawnPos;
    spawnPos.x = m_position.x + (m_size.x * 0.50f);
    spawnPos.y = m_position.y + (m_size.y * 0.50f) - (m_projectileSize.y * 0.5f);

    Vector2 direction = m_target - spawnPos;

    if (direction == Vector2{}) {
        direction = { -1.0f, 0.0f };
    }

    m_shootTimer = m_shootCooldown;

    return new Projectile(
        renderer,
        m_projectilePath.c_str(),
        spawnPos,
        direction,
        m_projectileSpeed,
        m_projectileDamage,
        m_projectileSize,
        false,
        { 32.0f, 32.0f },
        0
    );
}

void SawEnemy::TakeDamage(int damage)
{
    m_currentHealth -= damage;
    if (m_currentHealth <= 0) {
        m_currentHealth = 0;
        m_anim.PlayAnimation(2, 10, 0.07f, false);
    }
    else {
        m_anim.PlayAnimation(1, 4, 0.06f, false);
    }
}
