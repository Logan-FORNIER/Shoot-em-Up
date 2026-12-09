#include "Movement.h"

void Movement::Move(float deltaTime, Vector2 direction)
{
	m_position = m_position + direction * (m_speed * deltaTime);
}

void Movement::SetPosition(Vector2 newPos)
{
	m_position = newPos;
}