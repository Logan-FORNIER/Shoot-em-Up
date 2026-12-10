#pragma once
#include "Attack.h"
#include "Circle.h"

class Entity;

class CrashAttack : public Attack
{
public:
    CrashAttack();
    bool Update(const Circle& kamikaze, const Circle& player, Entity& target);
};
