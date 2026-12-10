#pragma once
#include "Entity.h"
#include "Config.h"

class Enemy : public Entity
{
public:
	Enemy(SDL_Renderer* renderer, const Config& config, Vector2 position);
};
