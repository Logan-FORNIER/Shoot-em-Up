#include "GameManager.h"
#include "InputManager.h"
#include <SDL3/SDL.h>

void GameManager::Initialize(RenderingManager& rm, const Config& config) {
	Vector2 center = { rm.GetWidth() * 0.5f, rm.GetHeight() * 0.5f };
	m_player = std::make_unique<Player>(rm.GetRenderer(), config, center);

	Vector2 enemyPos = { rm.GetWidth() + 100.0f, rm.GetHeight() * 0.5f };
	float enemyStopX = rm.GetWidth() * 0.75f;
	m_enemy.push_back(std::make_unique<Enemy>(rm.GetRenderer(), config, enemyPos, enemyStopX));

	Vector2 kamikazePos = { rm.GetWidth() + 100.0f, rm.GetHeight() * 0.7f };
	m_enemy.push_back(std::make_unique<KamikazeEnemy>(rm.GetRenderer(), config, kamikazePos));

	m_isRunning = true;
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

		for (int i = 0; i < m_enemy.size();) {
			m_enemy[i]->Update(deltaTime, m_player->GetPosition());

			if (!m_player->IsDead()) {
				if (std::unique_ptr<Projectile> proj = m_enemy[i]->TryShoot(renderer)) {
					m_projectiles.push_back(std::move(proj));
				}

				if (m_enemy[i]->Intersects(*m_player)) {
					if (m_enemy[i]->GetContactDamage() > 0) {
						m_player->TakeDamage(m_enemy[i]->GetContactDamage());
					}
					m_enemy[i]->TakeDamage(m_enemy[i]->GetCurrentHealth());
				}
			}

			if (m_enemy[i]->IsDead()) {
				m_enemy.erase(m_enemy.begin() + i);
			}
			else {
				i++;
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
				for (const std::unique_ptr<Enemy>& enemy : m_enemy) {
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
				m_projectiles.erase(m_projectiles.begin() + i);
			}
			else {
				i++;
			}
		}
		
		rm.Clear();
		
		for (const std::unique_ptr<Enemy>& enemies : m_enemy) {
			enemies->Draw(renderer);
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
