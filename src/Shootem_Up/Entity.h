#pragma once
#include <SDL3/SDL.h>
#include "Vector2.h"
#include "Movement.h"
#include "Attack.h"

class Entity
{
private:
	int m_maxHealth;
	int m_currentHealth = m_maxHealth;
	float m_speed;

	Vector2 m_position;
	Vector2 m_size;

	Attack* m_attack = nullptr;
	Movement* m_movement = nullptr;

	SDL_Texture* m_texture = nullptr;

public:
	Entity(SDL_Renderer* renderer, const char* path, int health, float speed, Vector2 size = {50.f, 50.f}) : m_maxHealth(health), m_speed(speed), m_size(size) {}

	void TakeDamage(int damage);

	void Move(Vector2 translation);

	Vector2 GetPosition() { return m_position; }
	Vector2 GetSize() { return m_size; }
	int GetCurrentHealth() { return m_currentHealth; }

};

