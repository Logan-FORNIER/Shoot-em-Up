#pragma once
#include <SDL3/SDL.h>
#include "Vector2.h"
class Entity
{
private:
	int m_maxHealth;
	int m_currentHealth;
	float m_speed;

	Vector2 m_position;

public:
	Entity(int health, float speed) : m_maxHealth(health), m_speed(speed) {}

	void TakeDamage(int damage);

	void Move(Vector2 translation);

};

