#include "TargetedShot.h"

TargetedShot::TargetedShot() : Shoot(0.7f)
{
}

Projectile* TargetedShot::FireAtTarget(SDL_Renderer* renderer, const char* path,
                                      Vector2 spawnPos, Vector2 playerPosition,
                                      float speed, int damage)
{
    if (!CanAttack()) {
        return nullptr;
    }

    targetPos = playerPosition;
    const Vector2 offset = targetPos - spawnPos;
    const float distance = offset.GetDistance();
    if (distance == 0.0f) {
        return nullptr;
    }

    return Fire(renderer, path, spawnPos, offset / distance, speed, damage);
}
