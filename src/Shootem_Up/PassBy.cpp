#include "PassBy.h"

PassBy::PassBy() : PassBy(0.0f, {}) {}

PassBy::PassBy(float speed, Vector2 position)
    : Movement(speed, position)
{
}

void PassBy::Move(float deltaTime, Vector2)
{
    Movement::Move(deltaTime, {-1.0f, 0.0f});
}
