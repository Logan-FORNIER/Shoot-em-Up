#pragma once
#include "Shoot.h"

class TargetedShot : public Shoot
{
private:
    Vector2 targetPos{};

public:
    TargetedShot();

    Projectile* FireAtTarget(SDL_Renderer* renderer, const char* path,
                             Vector2 spawnPos, Vector2 playerPosition,
                             float speed, int damage = 10);
};
