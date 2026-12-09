#include "GameManager.h"

void GameManager::Initialize(float w, float h, SDL_Renderer* renderer, RenderingManager& rm, const Config& config) {
	SDL_Log("Initialize -> Has PLAYER_SPEED=%d | Has PLAYER_HEALTH=%d",
		config.Has("PLAYER_SPEED") ? 1 : 0,
		config.Has("PLAYER_HEALTH") ? 1 : 0);

	float playerSpeed = config.GetFloat("PLAYER_SPEED", 300.0f);
	int playerHealth = config.GetInt("PLAYER_HEALTH", 100);

	SDL_Log("Initialize -> playerSpeed=%f | playerHealth=%d", playerSpeed, playerHealth);

	m_player = new Player(renderer, "assets/player.png", playerHealth, playerSpeed, { 64.0f, 64.0f });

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

		rm.DrawColor();
		rm.CleanRenderer();

		m_c1.Draw(renderer);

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