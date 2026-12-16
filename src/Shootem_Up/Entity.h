#pragma once
#include <SDL3/SDL.h>
#include "Vector2.h"
#include "Sprite.h"
#include "Animation.h"
#include "Movement.h"
#include "Attack.h"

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

	Movement m_movement;
	Attack m_attack;

	float m_hitboxLeft = 0.0f;
	float m_hitboxRight = 0.0f;
	float m_hitboxTop = 0.0f;
	float m_hitboxBottom = 0.0f;

	void SetupAnimation(float frameW, float frameH);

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
	bool IsOutOfScreen(float width, float height) const;
	virtual void TakeDamage(int damage);

	void SetPosition(Vector2 position) { m_position = position; }

	void PlayIdleAnim() { m_anim.PlayAnimation(0, 4, 0.15f); }
	void PlayMoveAnim() { m_anim.PlayAnimation(1, 4, 0.08f); }
	void PlayDamagedAnim() { m_anim.PlayAnimation(2, 4, 0.1f, false); }
	void PlayDeathAnim() { m_anim.PlayAnimation(3, 10, 0.1f, false); }
	void PlaySpawnAnim() { m_anim.PlayAnimation(4, 8, 0.1f, false); }

	bool Intersects(const Entity& other) const;
	SDL_FRect GetHitbox() const;
	bool IsDead() const { return m_currentHealth <= 0; }

	Vector2 GetPosition() const { return m_position; }
	Vector2 GetSize() const { return m_size; }
	float GetRadius() const { return m_radius; }
	int GetCurrentHealth() const { return m_currentHealth; }
	bool GetIsAnimationPlaying();
	bool GetIsAnimationDamagePlaying();
	bool GetIsAnimationSpawnPlaying();
};
