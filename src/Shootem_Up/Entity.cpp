#include "pch.h"
#include "Entity.h"

void Entity::TakeDamage(int damage)
{
	currentHealth - damage;
}
