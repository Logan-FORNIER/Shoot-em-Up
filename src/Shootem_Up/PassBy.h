#pragma once
#include "Movement.h"

class PassBy : public Movement
{
public:
    PassBy();
    PassBy(float speed, Vector2 position);

    void Move(float deltaTime, Vector2 direction = {}) override;
};
