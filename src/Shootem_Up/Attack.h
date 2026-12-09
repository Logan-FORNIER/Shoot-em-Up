#pragma once
#include "Vector2.h"

class Attack
{
private:
	float m_cooldown;

public:
	Attack(float cooldown) : m_cooldown(cooldown) {}
	void AimAtTarget(Vector2 targetPos);

};

