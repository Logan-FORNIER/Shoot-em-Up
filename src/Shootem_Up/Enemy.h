#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include "Vector2.h"
#include "Entity.h"
#include "Projectile.h"

class Enemy : public Entity
{
protected:
	int m_contactDamage = 0;

	Enemy(
		SDL_Renderer* renderer,
		const char* spritePath,
		Vector2 position,
		Vector2 size,
		float speed,
		int health,
		float radius,
		int contactDamage
	);

public:
	virtual void Update(float deltaTime, Vector2 playerPos) = 0;
	virtual Projectile* TryShoot(SDL_Renderer* renderer);
	virtual void TryShootArc(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles);
	virtual void TryShootPhase2(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles);
	int GetContactDamage() const { return m_contactDamage; }
};
