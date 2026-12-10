#pragma once
#include <SDL3/SDL.h>
#include "Attack.h"
#include "Projectile.h"

class Shoot : public Attack
{
public:
	Shoot(float cooldown = 0.2f);

	Projectile* Fire(SDL_Renderer* renderer, const char* path, Vector2 spawnPos, Vector2 direction, float speed, int damage = 10);
};