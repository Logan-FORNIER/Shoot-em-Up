#pragma once
#include "Vector2.h"
#include <vector>

class Entity;
class Enemy;

class Movement
{
public:
	void FollowPlayer(Entity& entity, Vector2 playerPos, float deltaTime);
	void StayAt(Entity& entity, float stopX, float deltaTime);
	void Straight(Entity& entity, Vector2 direction, float deltaTime);
	void Spinning(Entity& entity, float spinSpeed, float deltaTime);
	void Homing(Entity& entity, const std::vector<Enemy*>& enemies, Vector2& direction);
};