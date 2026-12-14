#include "GameManager.h"
#include "InputManager.h"
#include <SDL3/SDL.h>

void GameManager::Initialize(RenderingManager& rm, const Config& config) {
	Vector2 center = { rm.GetWidth() * 0.5f, rm.GetHeight() * 0.5f };
	m_player = new Player(rm.GetRenderer(), config, center, rm.GetHeight());

	Vector2 enemyPos = { rm.GetWidth() + 100.0f, rm.GetHeight() * 0.5f };
	float enemyStopX = rm.GetWidth() * 0.75f;
	m_enemy.push_back(new Enemy(rm.GetRenderer(), config, enemyPos, enemyStopX, rm.GetHeight()));

	Vector2 kamikazePos = { rm.GetWidth() + 100.0f, rm.GetHeight() * 0.7f };
	m_enemy.push_back(new KamikazeEnemy(rm.GetRenderer(), config, kamikazePos, rm.GetHeight()));

	m_isRunning = true;

	std::ifstream levelFile(config.GetString("LEVEL_PATH", "../../config/level.txt"));
	if (levelFile.is_open()) //Securité de chargement du Level.txt
	{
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

}

void GameManager::Run(RenderingManager& rm, const Config& config) {
	int msTarget = config.GetInt("MS_TARGET", 16);
	float deltaTime = msTarget / 1000.0f;
	float TextTimer = 0.0f;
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
			TextTimer += deltaTime;

			if (input.IsKeyDown(SDL_SCANCODE_SPACE) || input.IsKeyDown(SDL_SCANCODE_RETURN)) {
				m_state = GameState::Playing;
			}

			rm.Clear();
			rm.DrawBackground(deltaTime);
			rm.DrawStartScreen(TextTimer);
			rm.Present();
		}
		else if (m_state == GameState::Playing) {
			if (m_player && !m_player->IsDead()) {
				m_player->Input(rm.GetWidth(), rm.GetHeight(), deltaTime);
				m_player->Update(deltaTime);
			}

			for (int i = 0; i < m_enemy.size();) {
				m_enemy[i]->Update(deltaTime, m_player->GetPosition());

				if (!m_player->IsDead()) {
					if (Projectile* proj = m_enemy[i]->TryShoot(renderer)) {
						m_projectiles.push_back(std::move(proj));
					}

				if (m_enemy[i]->Intersects(*m_player)) {
					if (m_enemy[i]->GetContactDamage() > 0) {
						m_player->TakeDamage(m_enemy[i]->GetContactDamage());
					}
					m_enemy[i]->TakeDamage(m_enemy[i]->GetCurrentHealth());
				}
			}
			else
			{
				m_player->PlayDeathAnim();
			}

				if (m_enemy[i]->IsDead()) {
					delete m_enemy[i];
					m_enemy.erase(m_enemy.begin() + i);
				}
				else {
					i++;
				}
			}

			if (m_player && !m_player->IsDead()) {
				if (input.IsMouseButtonDown(SDL_BUTTON_LEFT)) {
					if (Projectile* proj = m_player->TryShoot(renderer)) {
						m_projectiles.push_back(std::move(proj));
					}
				}
			}

			for (size_t i = 0; i < m_projectiles.size(); ) {
				m_projectiles[i]->Update(deltaTime);

				bool hit = false;
				if (m_projectiles[i]->IsFromPlayer()) {
					for (Enemy* enemy : m_enemy) {
						if (enemy && !enemy->IsDead() && m_projectiles[i]->Intersects(*enemy)) {
							m_projectiles[i]->DamageTarget(*enemy);
							hit = true;
							break;
						}
					}
				}
				else {
					if (m_player && !m_player->IsDead() && m_projectiles[i]->Intersects(*m_player)) {
						m_projectiles[i]->DamageTarget(*m_player);
						hit = true;
					}
				}

				if (hit || m_projectiles[i]->IsOutOfScreen(rm.GetWidth(), rm.GetHeight())) {
					delete m_projectiles[i];
					m_projectiles.erase(m_projectiles.begin() + i);
				}
				else {
					i++;
				}
			}

			rm.Clear();
			rm.DrawBackground(deltaTime);

			for (const Enemy* enemies : m_enemy) {
				enemies->Draw(renderer);
			}

			for (const Projectile* proj : m_projectiles) {
				proj->Draw(renderer);
			}

			if (m_player && !m_player->IsDead()) {
				m_player->Draw(renderer);
			}

			rm.Present();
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

void GameManager::SpawnEntitiesFromLevel(SDL_Renderer* renderer, const Config& config, float screenWidth, float screenHeight)
{
	if (!m_level) return; // securité si niveau n'existe pas

	const float Width = screenWidth / static_cast<float>(m_level->GetWidth());
	const float Height = screenHeight / static_cast<float>(m_level->GetHeight());

	for (size_t y = 0; y < m_level->GetHeight(); y++)
	{
		for (size_t x = 0; x < m_level->GetWidth(); x++)
		{
			Tile tile = m_level->GetCell(x, y);

			Vector2 position = { (static_cast<float>(x) + 0.5f) * Width, (static_cast<float>(y) + 0.5f) * Height };

			if (tile == Tile::EnemyHover) {
				m_enemy.push_back(new Enemy(renderer, config, position, position.x, screenHeight));
			}
			else if (tile == Tile::EnemyKamikaze) {
				m_enemy.push_back(new KamikazeEnemy(renderer, config, position, screenHeight));
			}
		}
	}
}
