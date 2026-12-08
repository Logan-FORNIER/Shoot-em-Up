#pragma once
#include "Entity.h"

class Obstacle : public Entity
{
public:
	Obstacle(SDL_Renderer* renderer, const char* path, int health, float speed, Vector2 size) : Entity(renderer, path, health, speed, size) {}

};

