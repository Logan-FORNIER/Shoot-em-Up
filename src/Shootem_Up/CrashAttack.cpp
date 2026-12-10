#include "CrashAttack.h"
#include "Entity.h"

CrashAttack::CrashAttack() : Attack(0.0f)
{
}

bool CrashAttack::Update(const Circle& kamikaze, const Circle& player, Entity& target)
{
    if (!Intersects(&kamikaze, &player)) {
        return false;
    }

    target.TakeDamage(25);
    return true;
}
