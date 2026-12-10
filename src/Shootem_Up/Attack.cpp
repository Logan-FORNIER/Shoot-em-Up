#include "Attack.h"

void Attack::Update(float deltaTime)
{
	if (m_timer > 0.0f) {
		m_timer -= deltaTime;
		if (m_timer < 0.0f) {
			m_timer = 0.0f;
		}
	}
}
