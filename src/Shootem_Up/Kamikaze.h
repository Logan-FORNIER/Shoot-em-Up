#pragma once
#include "Movement.h"

class Kamikaze : public Movement
{
private:
    Vector2 m_targetPosition{};
    Vector2 m_direction{};
    float m_distanceToTarget = 0.0f;

public:
    Kamikaze();
    Kamikaze(float speed, Vector2 position);

    void SetTarget(Vector2 targetPosition);
    void GoToPlayer();
    void Move(float deltaTime, Vector2 direction = {}) override;
};
