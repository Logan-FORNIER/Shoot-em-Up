#include "player.h"

void Player::PlayerInput(Drawable& form, RenderingManager& rm, float deltaTime) {
	InputManager& input = InputManager::Instance();
	Movement* movement = GetMovement();
	if (!movement) {
		return;
	}

	movement->SetPosition(form.GetPosition({ 0.5f, 0.5f }));

	bool isMoving = false;
	Vector2 direction = { 0.0f, 0.0f };

	input.Update();
	if (input.IsKeyDown(SDL_SCANCODE_W)) {
		if (form.GetPosition({ 0.5f, 0.0f }).y > 0.0f) {
			direction.y -= 1.0f;
			isMoving = true;
		}
	}
	if (input.IsKeyDown(SDL_SCANCODE_A)) {
		if (form.GetPosition({ 0.0f, 0.5f }).x > 0.0f) {
			direction.x -= 1.0f;
			isMoving = true;
		}
	}
	if (input.IsKeyDown(SDL_SCANCODE_S)) {
		if (form.GetPosition({ 0.5f, 1.0f }).y < rm.GetHeight()) {
			direction.y += 1.0f;
			isMoving = true;
		}
	}
	if (input.IsKeyDown(SDL_SCANCODE_D)) {
		if (form.GetPosition({ 1.0f, 0.5f }).x < rm.GetWidth()) {
			direction.x += 1.0f;
			isMoving = true;
		}
	}

	if (isMoving) {
		movement->Move(deltaTime, direction);
		form.SetPosition(movement->GetPosition(), { 0.5f, 0.5f });
	}

	Vector2 centerPos = movement->GetPosition();
	m_sprite.SetPosition({
		centerPos.x - m_sprite.m_dstRect.w * 0.5f,
		centerPos.y - m_sprite.m_dstRect.h * 0.5f
	});

	if (isMoving) { m_anim.Play(1, 4, 0.08f); }
	else { m_anim.Play(0, 4, 0.15f); }
}

void Player::Update(float deltatime)
{
	m_anim.Update(deltatime, m_sprite.m_srcRect);
	if (GetAttack()) {
		GetAttack()->Update(deltatime);
	}
}

Projectile* Player::TryShoot(SDL_Renderer* renderer)
{
	Shoot* shoot = dynamic_cast<Shoot*>(GetAttack());
	Movement* movement = GetMovement();
	if (!shoot || !movement) {
		return nullptr;
	}

	Vector2 centerPos = movement->GetPosition();
	Vector2 spawnPos = {
		centerPos.x + m_sprite.m_dstRect.w * 0.45f,
		centerPos.y
	};

	return shoot->Fire(
		renderer,
		"../../res/Shootem_Up/SciFiStarships/starships/kit/bullets/orb_small/orb_small_cyan.png",
		spawnPos,
		{ 1.0f, 0.0f },
		900.0f,
		10
	);
}
