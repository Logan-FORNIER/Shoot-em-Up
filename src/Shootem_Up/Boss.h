#pragma once
#include "Entity.h"

class Boss : public Entity
{
public:
	Boss(SDL_Renderer* renderer, const char* path, int health, float speed, Vector2 size) : Entity(renderer, path, health, speed, size) {}

	bool isDead();
};

