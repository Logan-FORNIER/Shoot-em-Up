#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include "Vector2.h"

class Entity;
class Projectile;

class Attack
{
public:
	void ChargedArc(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles, const char* spritePath, Vector2 spawnPos, float speed, int damage, Vector2 size, bool isFromPlayer, Vector2 animeSize, int animeRow, int count);
	bool OnContact(Entity& entity, Entity& target, int damage);
	Projectile* Shot(SDL_Renderer* renderer, const char* spritePath, Vector2 spawnPos, Vector2 direction, float speed, int damage, Vector2 size, bool isFromPlayer, Vector2 animeSize, int animeRow);
};
