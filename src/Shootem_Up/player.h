#pragma once
#include "Entity.h"
#include "Drawable.h"
#include "RenderingManager.h"
#include "InputManager.h"

class Player : public Entity
{
public:
	Player(SDL_Renderer* renderer, const char* path, int health, float speed, Vector2 size) : Entity(renderer, path, health, speed, size) {}

	void PlayerInput(Drawable& form, RenderingManager& rm, float deltaTime);
};

