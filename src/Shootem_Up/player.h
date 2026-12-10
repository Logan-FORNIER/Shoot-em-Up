#pragma once
#include "Entity.h"
#include "Drawable.h"
#include "RenderingManager.h"
#include "InputManager.h"
#include "Sprite.h"
#include "Animation.h"
#include "Shoot.h"

class Player : public Entity
{
public:
	Sprite m_sprite;
	Animation m_anim;

	Player(SDL_Renderer* renderer, const char* path, int health, float speed, Vector2 size)
		: Entity(renderer, path, health, speed, size),
		m_sprite(renderer, path, size)
	{
		m_anim.frameWidth = 96.0f;
		m_anim.frameHeight = 48.0f;
		m_anim.Play(0, 4, 0.15f);
		SetAttack(new Shoot(0.2f));
	}

	void PlayerInput(Drawable& form, RenderingManager& rm, float deltaTime);
	void Update(float deltatime);
	Projectile* TryShoot(SDL_Renderer* renderer);
};

