#pragma once
#include "Entity.h"
#include "Sprite.h"
#include "Animation.h"

class Projectile : public Entity
{
private:
	int m_damage;
	float m_projectileSpeed;
	Vector2 m_direction;
	Sprite m_sprite;
	Animation m_anim;

public:
	Projectile(SDL_Renderer* renderer, const char* path, Vector2 position, Vector2 direction, float speed, int damage = 10, Vector2 size = { 24.0f, 24.0f });

	void Update(float deltaTime);
	void Draw(SDL_Renderer* renderer);
	bool IsOutOfBounds(float width, float height) const;
	void DamageTarget(Entity* target);
};