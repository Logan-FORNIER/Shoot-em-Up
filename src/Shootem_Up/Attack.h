#pragma once
#include "Vector2.h"

class Attack
{
protected:
	float m_cooldown;
	float m_timer = 0.0f;

public:
	Attack(float cooldown) : m_cooldown(cooldown) {}
	virtual ~Attack() = default;

	void Update(float deltaTime);
	bool CanAttack() const { return m_timer <= 0.0f; }
	void ResetCooldown() { m_timer = m_cooldown; }
	float GetCooldown() const { return m_cooldown; }

	void AimAtTarget(Vector2 targetPos);
};

