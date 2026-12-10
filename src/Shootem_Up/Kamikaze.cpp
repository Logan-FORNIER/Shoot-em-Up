#include "Kamikaze.h"
#include <algorithm>

Kamikaze::Kamikaze() : Kamikaze(0.0f, {}) {}

Kamikaze::Kamikaze(float speed, Vector2 position)
    : Movement(speed, position), m_targetPosition(position)
{
}

void Kamikaze::SetTarget(Vector2 targetPosition)
{
    m_targetPosition = targetPosition;
}

void Kamikaze::GoToPlayer()
{
    const Vector2 offset = m_targetPosition - GetPosition();
    m_distanceToTarget = offset.GetDistance();

    if (m_distanceToTarget == 0.0f) {
        m_direction = {};
        return;
    }

    m_direction = offset / m_distanceToTarget;
}

void Kamikaze::Move(float deltaTime, Vector2)
{
    GoToPlayer();

    const float step = (std::min)(GetSpeed() * deltaTime, m_distanceToTarget);
    SetPosition(GetPosition() + m_direction * step);
}
