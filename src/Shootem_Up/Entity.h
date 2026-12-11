#pragma once
#include <SDL3/SDL.h>
#include "Vector2.h"
#include "Sprite.h"
#include "Animation.h"

class Entity
{
protected:
	Vector2 m_position;
	Vector2 m_size;
	float m_speed;
	float m_radius;
	int m_maxHealth;
	int m_currentHealth;

	SDL_FlipMode m_flip = SDL_FLIP_NONE;

	Sprite m_sprite;
	Animation m_anim;

public:
	Entity(
		SDL_Renderer* renderer,
		const char* spritePath,
		Vector2 position,
		Vector2 size,
		float speed,
		int health,
		float radius
	);
	virtual ~Entity() = default;

	virtual void Update(float deltaTime);
	virtual void Draw(SDL_Renderer* renderer) const;

	void Move(Vector2 direction, float deltaTime);
	void TakeDamage(int damage);
	bool Intersects(const Entity& other) const;

	bool IsDead() const { return m_currentHealth <= 0; }
	Vector2 GetPosition() const { return m_position; }
	Vector2 GetSize() const { return m_size; }
	float GetRadius() const { return m_radius; }
	int GetCurrentHealth() const { return m_currentHealth; }
};
