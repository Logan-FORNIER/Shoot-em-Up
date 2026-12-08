#include "pch.h"
#include "GameManager.h"

void GameManager::Initialize(float w, float h, SDL_Renderer* renderer) {
	m_c1.SetPosition({ w / 2.f, h / 2.f }, { 0.5f, 0.5f });

	m_c1.Draw(renderer);

	Loop(renderer);

	isRunning = true;
}

void GameManager::Loop(SDL_Renderer* renderer) {
	InputManager& input = InputManager::Instance();
	input.Update();

	while (isRunning) {
		if (input.IsKeyDown(SDL_SCANCODE_W)) {
			m_c1.Move({ 0.0f, -300.f });
		}

		m_c1.Draw(renderer);
	}
}

void GameManager::Shutdown() {
}