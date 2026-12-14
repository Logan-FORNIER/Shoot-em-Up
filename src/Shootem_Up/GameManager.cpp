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
		try {
			m_level = new Level(levelFile);
			SpawnEntitiesFromLevel(rm.GetRenderer(), config, rm.GetWidth(), rm.GetHeight());
		}
		catch (const std::invalid_argument& e) {
			SDL_Log("Erreur de chargement du niveau : %s", e.what());
		}
	}
	else {
		SDL_Log("Impossible d'ouvrir level.txt");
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
		Uint64 start = SDL_GetTicks();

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
			if (m_player && !m_player->IsDead()) {
				m_player->Input(rm.GetWidth(), rm.GetHeight(), deltaTime);
				m_player->Update(deltaTime);

				if (input.IsMouseButtonDown(SDL_BUTTON_LEFT)) {
					if (Projectile* proj = m_player->TryShoot(renderer)) {
						m_projectiles.push_back(proj);
					}
				}
			}

			UpdateEnemies(renderer, deltaTime);
			UpdateProjectiles(rm, deltaTime);
			Render(rm, deltaTime);
		}

		Uint64 elapsed = SDL_GetTicks() - start;
		if (elapsed < static_cast<Uint64>(msTarget)) {
			SDL_Delay(static_cast<Uint32>(msTarget - elapsed));
			deltaTime = msTarget / 1000.0f;
		}
		else {
			deltaTime = elapsed / 1000.0f;
		}
	}
}

void GameManager::UpdateEnemies(SDL_Renderer* renderer, float deltaTime)
{
	for (size_t i = 0; i < m_enemies.size(); ) {
		Enemy* enemy = m_enemies[i];
		enemy->Update(deltaTime, m_player->GetPosition());

		if (m_player && !m_player->IsDead()) {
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

		if (enemy->IsDead()) {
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
	for (size_t i = 0; i < m_projectiles.size(); ) {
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
		else if (m_player && !m_player->IsDead() && proj->Intersects(*m_player)) {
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
	if (m_player && !m_player->IsDead()) {
		m_player->Draw(renderer);
	}

	rm.Present();
}

void GameManager::SpawnEntitiesFromLevel(SDL_Renderer* renderer, const Config& config, float screenWidth, float screenHeight)
{
	if (!m_level) { return; }

	float tileW = screenWidth / static_cast<float>(m_level->GetWidth());
	float tileH = screenHeight / static_cast<float>(m_level->GetHeight());

	for (size_t y = 0; y < m_level->GetHeight(); y++) {
		for (size_t x = 0; x < m_level->GetWidth(); x++) {
			Tile tile = m_level->GetCell(x, y);
			Vector2 pos = { (x + 0.5f) * tileW, (y + 0.5f) * tileH };

			if (tile == Tile::EnemyHover) {
				m_enemies.push_back(new Enemy(renderer, config, pos, pos.x, screenHeight));
			}
			else if (tile == Tile::EnemyKamikaze) {
				m_enemies.push_back(new KamikazeEnemy(renderer, config, pos, screenHeight));
			}
		}
	}
}
