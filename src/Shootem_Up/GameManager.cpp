#include "GameManager.h"
#include "InputManager.h"
#include <SDL3/SDL.h>

void GameManager::Initialize(RenderingManager& rm, const Config& config) {
	Vector2 center = { rm.GetWidth() * 0.5f, rm.GetHeight() * 0.5f };
	m_player = std::make_unique<Player>(rm.GetRenderer(), config, center);

	Vector2 enemyPos = { rm.GetWidth() * 0.75f, rm.GetHeight() * 0.5f };
	m_enemy = std::make_unique<Enemy>(rm.GetRenderer(), config, enemyPos);
	m_isRunning = true;

	std::ifstream levelFile(".. / .. / config/level.txt");
	if (levelFile.is_open()) //Securité de chargement du Level.txt
	{
		try {
			m_level = new Level(levelFile);
			SpawnEntitiesFromLevel(rm.GetRenderer(), config);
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
	InputManager& input = InputManager::Instance();
	SDL_Renderer* renderer = rm.GetRenderer();

	while (m_isRunning) {
		Uint64 start = SDL_GetTicks();

		input.Update();
		if (input.IsQuitRequested() || input.IsKeyDown(SDL_SCANCODE_ESCAPE)) {
			m_isRunning = false;
			break;
		}

		if (m_player && !m_player->IsDead()) {
			m_player->Input(rm.GetWidth(), rm.GetHeight(), deltaTime);
			m_player->Update(deltaTime);
		}

		if (m_enemy && !m_enemy->IsDead()) {
			m_enemy->Update(deltaTime);
			if (m_player && !m_player->IsDead()) {
				if (std::unique_ptr<Projectile>proj = m_enemy->TryShoot(renderer)) {
					m_projectiles.push_back(std::move(proj));
				}
			}
		}

		if (m_player && !m_player->IsDead()) {
			if (input.IsMouseButtonDown(SDL_BUTTON_LEFT)) {
				if (std::unique_ptr<Projectile> proj = m_player->TryShoot(renderer)) {
					m_projectiles.push_back(std::move(proj));
				}
			}
		}

		for (size_t i = 0; i < m_projectiles.size(); ) {
			m_projectiles[i]->Update(deltaTime);

			bool hit = false;
			if (m_projectiles[i]->IsFromPlayer()) {
				if (m_enemy && !m_enemy->IsDead() && m_projectiles[i]->Intersects(*m_enemy)) {
					m_projectiles[i]->DamageTarget(*m_enemy);
					hit = true;
				}
			}
			else {
				if (m_player && !m_player->IsDead() && m_projectiles[i]->Intersects(*m_player)) {
					m_projectiles[i]->DamageTarget(*m_player);
					hit = true;
				}
			}

			if (hit || m_projectiles[i]->IsOutOfScreen(rm.GetWidth(), rm.GetHeight())) {
				m_projectiles.erase(m_projectiles.begin() + i);
			}
			else {
				i++;
			}
		}
		
		rm.Clear();

		if (m_enemy && !m_enemy->IsDead()) {
			m_enemy->Draw(renderer);
		}
		
		for (const std::unique_ptr<Projectile>& proj : m_projectiles) {
			proj->Draw(renderer);
		}

		if (m_player && !m_player->IsDead()) {
			m_player->Draw(renderer);
		}

		rm.Present();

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

void GameManager::SpawnEntitiesFromLevel(SDL_Renderer* renderer, const Config& config)
{
	if (!m_level) return; // securité si niveau n'existe pas

	float tileSize = static_cast<float>(config.GetInt("TILE_SIZE", 64));

	for (size_t y = 0; y < m_level->GetHeight(); y++)
	{
		for (size_t x = 0; x < m_level->GetWidth(); x++)
		{
			Tile tile = m_level->GetCell(x, y);

			Vector2 position = { x * tileSize + tileSize * 0.5f, y * tileSize + tileSize * 0.5f };

			//Todo : If (tile == 'X')
		}
	}
}
