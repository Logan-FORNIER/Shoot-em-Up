#pragma once
#include <memory>
#include <vector>

#include "Config.h"
#include "RenderingManager.h"
#include "player.h"
#include "Projectile.h"
#include "Enemy.h"
#include "KamikazeEnemy.h"

class GameManager
{
private:
	bool m_isRunning = false;
	std::unique_ptr<Player> m_player;
	std::vector<std::unique_ptr<Projectile>> m_projectiles;
	std::vector<std::unique_ptr<Enemy>> m_enemy;

public:
	GameManager() = default;

	void Initialize(RenderingManager& rm, const Config& config);
	void Run(RenderingManager& rm, const Config& config);
};
