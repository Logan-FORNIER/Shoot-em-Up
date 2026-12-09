#include "Entity.h"

void Entity::TakeDamage(int damage)
{
    m_currentHealth -= damage;
    if (m_currentHealth < 0) {
        m_currentHealth = 0;
    }
}
