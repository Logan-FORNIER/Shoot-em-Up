#pragma once
#include "Entity.h"

class Projectile : public Entity {
private:
	Vector2 m_direction;
	int m_damage;

public:
	Projectile(
		SDL_Renderer* renderer,
		const char* spritePath,
		Vector2 position,
		Vector2 direction,
		float speed,
		int damage = 10,
		Vector2 size = { 24.0f, 24.0f }
	);

	void Update(float deltaTime) override;
	bool IsOutOfScreen(float width, float height) const;
	void DamageTarget(Entity& target) const;
};
