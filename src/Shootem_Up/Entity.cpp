#include "Entity.h"

void Entity::TakeDamage(int damage)
{
    m_currentHealth -= damage;
    if (m_currentHealth < 0) {
        m_currentHealth = 0;
    }
}
/*
void Entity::Move(Vector2 translation)
{
	m_position = m_position + translation;
}	
*/