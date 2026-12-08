#include "pch.h"
#include "Entity.h"

void Entity::TakeDamage(int damage)
{
	m_currentHealth - damage;
}

void Entity::Move(Vector2 translation)
{
	m_position = m_position + translation;
}
