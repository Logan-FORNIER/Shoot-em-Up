#include "GameManager.h"
#include "InputManager.h"
#include <SDL3/SDL.h>

GameManager::~GameManager()
{
	delete m_player;
	delete m_level;

	for (Enemy* enemy : m_enemies) {
		delete enemy;
	}
	for (Projectile* proj : m_projectiles) {
		delete proj;
	}
}

void GameManager::Initialize(RenderingManager& rm, const Config& config)
{
	Vector2 center = { rm.GetWidth() * 0.5f, rm.GetHeight() * 0.5f };
	m_player = new Player(rm.GetRenderer(), config, center, rm.GetHeight());

	Vector2 enemyPos = { rm.GetWidth() + 100.0f, rm.GetHeight() * 0.5f };
	float enemyStopX = rm.GetWidth() * 0.75f;
	m_enemies.push_back(new Enemy(rm.GetRenderer(), config, enemyPos, enemyStopX, rm.GetHeight()));

	Vector2 kamikazePos = { rm.GetWidth() + 100.0f, rm.GetHeight() * 0.7f };
	m_enemies.push_back(new KamikazeEnemy(rm.GetRenderer(), config, kamikazePos, rm.GetHeight()));

	std::ifstream levelFile(config.GetString("LEVEL_PATH", "../../config/level.txt"));
	if (levelFile.is_open()) {
		m_level = new Level(levelFile);
		SpawnEntitiesFromLevel(rm.GetRenderer(), config, rm.GetWidth(), rm.GetHeight());
	}

	m_isRunning = true;
}

void GameManager::Run(RenderingManager& rm, const Config& config)
{
	int msTarget = config.GetInt("MS_TARGET", 16);
	float deltaTime = msTarget / 1000.0f;
	float textTimer = 0.0f;
	InputManager& input = InputManager::Instance();
	SDL_Renderer* renderer = rm.GetRenderer();

	while (m_isRunning) {
		float start = SDL_GetTicks();

		input.Update();
		if (input.IsQuitRequested() || input.IsKeyDown(SDL_SCANCODE_ESCAPE)) {
			m_isRunning = false;
			break;
		}

		if (m_state == GameState::Menu) {
			textTimer += deltaTime;
			if (input.IsKeyDown(SDL_SCANCODE_SPACE) || input.IsKeyDown(SDL_SCANCODE_RETURN)) {
				m_state = GameState::Playing;
			}

			rm.Clear();
			rm.DrawBackground(deltaTime);
			rm.DrawStartScreen(textTimer);
			rm.Present();
		}
		else if (m_state == GameState::Playing) {
			if (!m_player->IsDead()) {
				m_player->Input(rm.GetWidth(), rm.GetHeight(), deltaTime);

				if (input.IsMouseButtonDown(SDL_BUTTON_LEFT)) {
					if (Projectile* proj = m_player->TryShoot(renderer)) {
						m_projectiles.push_back(proj);
					}
				}
			}

			m_player->Update(deltaTime);
			UpdateEnemies(renderer, deltaTime);
			UpdateProjectiles(rm, deltaTime);
			Render(rm, deltaTime);

			if (m_player->IsDead() && !m_player->GetIsAnimationPlaying()) {
				m_state = GameState::GameOver;
			}

			if (m_enemies.empty() && !m_player->IsDead()) {
				m_state = GameState::Victory;
			}
		}
		else if (m_state == GameState::GameOver) {
			textTimer += deltaTime;

			rm.Clear();
			rm.DrawBackground(deltaTime);
			rm.DrawGameOverScreen(textTimer);
			rm.Present();
		}
		else if (m_state == GameState::Victory) {
			textTimer += deltaTime;

			rm.Clear();
			rm.DrawBackground(deltaTime);
			rm.DrawVictoryScreen(textTimer);
			rm.Present();
		}

		float elapsed = SDL_GetTicks() - start;
		if (elapsed < msTarget) {
			SDL_Delay(msTarget - elapsed);
			deltaTime = msTarget / 1000.0f;
		}
		else {
			deltaTime = elapsed / 1000.0f;
		}
	}
}

void GameManager::UpdateEnemies(SDL_Renderer* renderer, float deltaTime)
{
	for (int i = 0; i < m_enemies.size(); ) {
		Enemy* enemy = m_enemies[i];
		enemy->Update(deltaTime, m_player->GetPosition());

		if (!m_player->IsDead()) {
			if (Projectile* proj = enemy->TryShoot(renderer)) {
				m_projectiles.push_back(proj);
			}

			if (enemy->Intersects(*m_player)) {
				if (enemy->GetContactDamage() > 0) {
					m_player->TakeDamage(enemy->GetContactDamage());
				}
				enemy->TakeDamage(enemy->GetCurrentHealth());
			}
		}

		if (enemy->IsDead() && !enemy->GetIsAnimationPlaying()) {
			delete enemy;
			m_enemies.erase(m_enemies.begin() + i);
		}
		else {
			i++;
		}
	}
}

void GameManager::UpdateProjectiles(RenderingManager& rm, float deltaTime)
{
	for (int i = 0; i < m_projectiles.size(); ) {
		Projectile* proj = m_projectiles[i];
		proj->Update(deltaTime);

		bool hit = false;
		if (proj->IsFromPlayer()) {
			for (Enemy* enemy : m_enemies) {
				if (!enemy->IsDead() && proj->Intersects(*enemy)) {
					proj->DamageTarget(*enemy);
					hit = true;
					break;
				}
			}
		}
		else if (!m_player->IsDead() && proj->Intersects(*m_player)) {
			proj->DamageTarget(*m_player);
			hit = true;
		}

		if (hit || proj->IsOutOfScreen(rm.GetWidth(), rm.GetHeight())) {
			delete proj;
			m_projectiles.erase(m_projectiles.begin() + i);
		}
		else {
			i++;
		}
	}
}

void GameManager::Render(RenderingManager& rm, float deltaTime)
{
	SDL_Renderer* renderer = rm.GetRenderer();

	rm.Clear();
	rm.DrawBackground(deltaTime);

	for (const Enemy* enemy : m_enemies) {
		enemy->Draw(renderer);
	}
	for (const Projectile* proj : m_projectiles) {
		proj->Draw(renderer);
	}

	m_player->Draw(renderer);
	rm.DrawPlayerHealth(m_player->GetCurrentHealth());
	rm.Present();
}

void GameManager::SpawnEntitiesFromLevel(SDL_Renderer* renderer, const Config& config, float screenWidth, float screenHeight)
{
	if (!m_level) { return; }

	float tileW = screenWidth / static_cast<float>(m_level->GetWidth());
	float tileH = screenHeight / static_cast<float>(m_level->GetHeight());

	for (int y = 0; y < m_level->GetHeight(); y++) {
		for (int x = 0; x < m_level->GetWidth(); x++) {
			Tile tile = m_level->GetCell(x, y);
			Vector2 pos = { (x + 0.5f) * tileW, (y + 0.5f) * tileH };

			spawnPos.x = screenWidth;
			spawnPos.y = pos.y;

			if (tile == Tile::EnemyHover) {
				m_enemies.push_back(new Enemy(renderer, config, spawnPos, pos.x, screenHeight));
			}
			else if (tile == Tile::EnemyKamikaze) {
				m_enemies.push_back(new KamikazeEnemy(renderer, config, spawnPos, screenHeight));
			}
		}
	}
}
