#pragma once
#include <vector>
#include "Config.h"
#include "RenderingManager.h"
#include "player.h"
#include "Projectile.h"
#include "Enemy.h"
#include "KamikazeEnemy.h"
#include "Obstacle.h"
#include "Boss.h"
#include "Level.h"
#include "HomingProjectile.h"
#include "SawEnemy.h"
#include "HoverEnemy.h"
#include "AudioManager.h"

enum class GameState
{
	Menu,
	Playing,
	Pause,
	Options,
	GameOver,
	Victory,
	Credit
};

class GameManager
{
private:
	bool m_isRunning = false;
	GameState m_state = GameState::Menu;
	Player* m_player = nullptr;
	Boss* m_boss = nullptr;
	std::vector<Projectile*> m_projectiles;
	std::vector<HomingProjectile*> m_homingProjectiles;
	std::vector<Enemy*> m_enemies;
	std::vector<Obstacle*> m_obstacles;
	Level* m_level = nullptr;

	std::size_t m_nextColumn = 0;
	float m_timeUntilNextColumn = 0.0f;

	int m_deadEnemy = 0;

	void UpdateEnemies(SDL_Renderer* renderer, float deltaTime);
	void UpdateObstacles(RenderingManager& rm, float deltaTime);
	void UpdateProjectiles(RenderingManager& rm, float deltaTime);
	bool CheckProjectileHit(Projectile& shot);
	void Render(RenderingManager& rm, float deltaTime, bool present = true);
	void SpawnEntitiesFromLevel(SDL_Renderer* renderer, const Config& config,
	float screenWidth, float screenHeight, std::size_t column);

	float textTimer = 0.0f;
	int m_pauseSelection = 0;
	int m_optionsSelection = 0;
	AudioManager m_audio;
	bool m_audioInitialized = false;

	void UpdateMenu(RenderingManager& rm, float deltaTime);
	void UpdateRun(RenderingManager& rm, const Config& config, float deltaTime);
	void UpdateVictory(RenderingManager& rm, float deltaTime);
	void UpdateGameOver(RenderingManager& rm, float deltaTime);
	void UpdateCredit(RenderingManager& rm, const Config& config, float deltaTime);
	void UpdatePause(RenderingManager& rm, const Config& config);
	void UpdateOptions(RenderingManager& rm);

public:
	GameManager() {}
	~GameManager();

	void Update(RenderingManager& rm, const Config& config, float deltaTime);

	void Initialize(RenderingManager& rm, const Config& config);
	void Run(RenderingManager& rm, const Config& config);
};
