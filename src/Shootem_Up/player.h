#pragma once
#include "Entity.h"
#include "Drawable.h"
#include "RenderingManager.h"
#include "InputManager.h"
#include "Sprite.h"

class Player : public Entity
{
public:
	Sprite m_sprite;

	Player(SDL_Renderer* renderer, const char* path, int health, float speed, Vector2 size)
		: Entity(renderer, path, health, speed, size),
		m_sprite(renderer, path, size)
	{}

	void PlayerInput(Drawable& form, RenderingManager& rm, float deltaTime);
	void Update(float deltatime);
};

