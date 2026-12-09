#pragma once
#include "Entity.h"

class Player : public Entity
{
public:
	Player(SDL_Renderer* renderer, const char* path, int health, float speed, Vector2 size) : Entity(renderer, path, health, speed, size) {}
};

