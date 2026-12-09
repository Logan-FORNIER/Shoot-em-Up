#include "GameManager.h"

void GameManager::Initialize(float w, float h, SDL_Renderer* renderer, RenderingManager& rm, const Config& config) {
	float playerSpeed = config.GetFloat("PLAYER_SPEED", 300.0f);
	int playerHealth = config.GetInt("PLAYER_HEALTH", 100);
	m_player = new Player(renderer, "../../res/Shootem_Up/SciFiStarships/starships/solar_dominion/ships/kestrel/kestrel_side_blue.png", playerHealth, playerSpeed, { 128.0f, 64.0f });

	m_c1.SetPosition({ w / 2.f, h / 2.f }, { 0.5f, 0.5f });
	m_c1.Draw(renderer);

	isRunning = true;	

	Loop(renderer, rm, config);
}

void GameManager::Loop(SDL_Renderer* renderer, RenderingManager& rm, const Config& config) {
	int msTarget = config.GetInt("MS_TARGET", 16);

	InputManager& input = InputManager::Instance();

	float deltaTime = msTarget / 1000.0f;

	while (isRunning) {
		float start = static_cast<int>(SDL_GetTicks());

		input.Update();
		if (input.IsQuitRequested() || input.IsKeyDown(SDL_SCANCODE_ESCAPE)) {
			isRunning = false;
			break;
		}

		m_player->PlayerInput(m_c1, rm, deltaTime);
		m_player->Update(deltaTime);

		rm.DrawColor();
		rm.CleanRenderer();

		m_player->m_sprite.Draw(renderer);

		rm.RenderPresent();

		float elapsed = SDL_GetTicks() - start;
		float remain = msTarget - elapsed;

		if (elapsed < msTarget) {
			SDL_Delay(remain);
			deltaTime = msTarget / 1000.0f;
		}
		else {
			deltaTime = elapsed / 1000.0f;
		}
	}
}

void GameManager::Shutdown() {
}