#include "pch.h"
#include "Projectile.h"

void Projectile::DamageTarget(Entity* target)
{
	target->TakeDamage(m_damage);
}
