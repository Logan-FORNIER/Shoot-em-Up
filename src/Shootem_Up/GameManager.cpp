#include "pch.h"
#include "GameManager.h"

void GameManager::Initialize(float w, float h, SDL_Renderer* renderer, RenderingManager& rm) {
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
		if (input.IsKeyDown(SDL_SCANCODE_ESCAPE)) {
			isRunning = false;
			break;
		}
		if (input.IsQuitRequested() || input.IsKeyDown(SDL_SCANCODE_W)) {
			m_c1.Move({ 0.0f, -300.f * deltaTime });
		}
		if (input.IsQuitRequested() || input.IsKeyDown(SDL_SCANCODE_A)) {
			m_c1.Move({ -300.f * deltaTime, 0.0f });
		}
		if (input.IsQuitRequested() || input.IsKeyDown(SDL_SCANCODE_S)) {
			m_c1.Move({ 0.0f, 300.f * deltaTime });
		}
		if (input.IsQuitRequested() || input.IsKeyDown(SDL_SCANCODE_D)) {
			m_c1.Move({ 300.f * deltaTime, 0.0f });
		}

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