#pragma once
#include "Movement.h"

class Hover : public Movement
{
private:
    float m_stopX;

public:
    Hover();
    Hover(float speed, Vector2 position, float stopX);

    void Move(float deltaTime, Vector2 direction = {}) override;
    bool InPosition() const;
};
