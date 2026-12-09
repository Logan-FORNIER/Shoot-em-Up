#include "GameManager.h"

void GameManager::Initialize(float w, float h, SDL_Renderer* renderer, RenderingManager& rm) {
	m_player = new Player(renderer, "assets/player.png", 100, 300.0f, { 64.0f, 64.0f });

	m_c1.SetPosition({ w / 2.f, h / 2.f }, { 0.5f, 0.5f });
	m_c1.Draw(renderer);

	isRunning = true;	

	Loop(renderer, rm);
}

void GameManager::Loop(SDL_Renderer* renderer, RenderingManager& rm) {
	InputManager& input = InputManager::Instance();

	float deltaTime = 16 / 1000.0f;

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
		float remain = 16 - elapsed;

		if (elapsed < 16) {
			SDL_Delay(remain);
			deltaTime = 16 / 1000.0f;
		}
		else {
			deltaTime = elapsed / 1000.0f;
		}
	}
}

void GameManager::Shutdown() {
}