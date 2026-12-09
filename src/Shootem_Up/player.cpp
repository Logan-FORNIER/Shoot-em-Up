#include "pch.h"
#include "player.h"

void Player::PlayerInput(Drawable& form, RenderingManager& rm, float deltaTime) {
	InputManager& input = InputManager::Instance();

	input.Update();
	if (input.IsKeyDown(SDL_SCANCODE_W)) {
		if (form.GetPosition({ 0.5f, 0.0f }).y > 0.0f) {
			form.Move({ 0.0f, -300.f * deltaTime });
		}
	}
	if (input.IsKeyDown(SDL_SCANCODE_A)) {
		if (form.GetPosition({ 0.0f, 0.5f }).x > 0.0f) {
			form.Move({ -300.f * deltaTime, 0.0f });
		}
	}
	if (input.IsKeyDown(SDL_SCANCODE_S)) {
		if (form.GetPosition({ 0.5f, 1.0f }).y < rm.GetHeight()) {
			form.Move({ 0.0f, 300.f * deltaTime });
		}
	}
	if (input.IsKeyDown(SDL_SCANCODE_D)) {
		if (form.GetPosition({ 1.0f, 0.5f }).x < rm.GetWidth()) {
			form.Move({ 300.f * deltaTime, 0.0f });
		}
	}
}