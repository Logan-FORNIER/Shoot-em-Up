#pragma once
#include "Entity.h"

class Enemy : public Entity
{
public:
	Enemy(SDL_Renderer* renderer, const char* path, int health, float speed, Vector2 size) : Entity(renderer, path, health, speed, size) {}
};

