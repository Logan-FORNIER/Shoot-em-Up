#pragma once
#include "Entity.h"

class Projectile
{
private:
	int m_damage;
	float m_projectileSpeed;
	SDL_Texture* m_proyectileTexture;

public:
	Projectile(SDL_Renderer* renderer, const char* path, float speed);

	void DamageTarget(Entity* target);

};