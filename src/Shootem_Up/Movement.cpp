#include "Movement.h"
#include "Entity.h"
#include "Enemy.h"

void Movement::FollowPlayer(Entity& entity, Vector2 playerPos, float deltaTime) {
	entity.Move((playerPos - entity.GetPosition()).Normalized(), deltaTime);

	if (!entity.GetIsAnimationDamagePlaying() && !entity.GetIsAnimationSpawnPlaying()) {
		entity.PlayMoveAnim();
	}
}

void Movement::StayAt(Entity& entity, float stopX, float deltaTime) {
	bool isOnStopX;

	if (entity.GetPosition().x <= stopX) {
		isOnStopX = true;
	}
	else {
		isOnStopX = false;
	}

	if (isOnStopX == false) {
		entity.Move({ -1.0, 0.0f }, deltaTime);

		Vector2 position = entity.GetPosition();
		
		if (position.x < stopX) {
			position.x = stopX;
		}

		entity.SetPosition(position);
	}

	if (!entity.GetIsAnimationDamagePlaying() && !entity.GetIsAnimationSpawnPlaying()) {
		if (isOnStopX == false) {
			entity.PlayMoveAnim();
		}
		else {
			entity.PlayIdleAnim();
		}
	}
}

void Movement::Straight(Entity& entity, Vector2 direction, float deltaTime) {
	Vector2 normalizedDirection = direction.Normalized();

	entity.Move(normalizedDirection, deltaTime);
}

void Movement::Homing(Entity& entity, const std::vector<Enemy*>& enemies, Vector2& direction) {
	Vector2 entityPosition = entity.GetPosition();

	Enemy* closeToEntity = nullptr;
	
	float minDistance = 0.0f;

	for (int i = 0; i < enemies.size(); i++) {
		if (enemies[i]->IsDead()) {
			continue;
		}

		Vector2 distanceEntityEnemies = enemies[i]->GetPosition() - entityPosition;
		float distance = distanceEntityEnemies.Length();

		if (closeToEntity == nullptr || distance < minDistance) {
			closeToEntity = enemies[i];
			minDistance = distance;
		}
	}

	if (closeToEntity != nullptr) {
		Vector2 lookClosest = closeToEntity->GetPosition() - entityPosition;
		direction = lookClosest.Normalized();
	}
}