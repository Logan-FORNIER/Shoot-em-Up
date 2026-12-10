#include "Hover.h"
#include <algorithm>

Hover::Hover() : Hover(0.0f, {}, 0.0f) {}

Hover::Hover(float speed, Vector2 position, float stopX)
    : Movement(speed, position), m_stopX(stopX)
{
}

void Hover::Move(float deltaTime, Vector2)
{
    if (InPosition()) {
        return;
    }

    Vector2 position = GetPosition();
    position.x = (std::max)(m_stopX, position.x - GetSpeed() * deltaTime);
    SetPosition(position);
}

bool Hover::InPosition() const
{
    return GetPosition().x <= m_stopX;
}
