#pragma once
#include <memory>
#include <vector>
#include <fstream>

#include "Config.h"
#include "RenderingManager.h"
#include "player.h"
#include "Projectile.h"
#include "Enemy.h"
<<<<<<< HEAD
#include "KamikazeEnemy.h"
=======
#include "Level.h"
>>>>>>> 9ad3871feeb4d28f5e62c771237a6a71369f5530

class GameManager
{
private:
	bool m_isRunning = false;
	std::unique_ptr<Player> m_player;
	std::vector<std::unique_ptr<Projectile>> m_projectiles;
	std::vector<std::unique_ptr<Enemy>> m_enemy;

	Level* m_level = nullptr;

public:
	GameManager() = default;

	void Initialize(RenderingManager& rm, const Config& config);
	void Run(RenderingManager& rm, const Config& config);

	void SpawnEntitiesFromLevel(SDL_Renderer* renderer, const Config& config);
};
