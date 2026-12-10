#pragma once
#include <memory>
#include <vector>

#include "Config.h"
#include "RenderingManager.h"
#include "player.h"
#include "Projectile.h"

class GameManager
{
private:
	bool m_isRunning = false;
	std::unique_ptr<Player> m_player;
	std::vector<std::unique_ptr<Projectile>> m_projectiles;

public:
	GameManager() = default;

	void Initialize(RenderingManager& rm, const Config& config);
	void Run(RenderingManager& rm, const Config& config);
};
