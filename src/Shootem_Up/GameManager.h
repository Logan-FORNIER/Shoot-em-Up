#pragma once
#include <vector>
#include <fstream>

#include "Config.h"
#include "RenderingManager.h"
#include "player.h"
#include "Projectile.h"
#include "Enemy.h"

#include "KamikazeEnemy.h"

#include "Level.h"

enum class GameState
{
	Menu,
	Playing
};

class GameManager
{
private:
	bool m_isRunning = false;
	GameState m_state = GameState::Menu;
	Player* m_player;
	std::vector<Projectile*> m_projectiles;
	std::vector<Enemy*> m_enemy;

	Level* m_level = nullptr;

public:
	GameManager() {}

	void Initialize(RenderingManager& rm, const Config& config);
	void Run(RenderingManager& rm, const Config& config);

	void SpawnEntitiesFromLevel(SDL_Renderer* renderer, const Config& config, float screenWidth, float screenHeight);
};
