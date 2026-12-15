#include "HomingProjectile.h"

HomingProjectile::HomingProjectile(
	SDL_Renderer* renderer,
	const char* spritePath,
	Vector2 position,
	Vector2 direction,
	float speed,
	int damage,
	Vector2 size,
	bool isFromPlayer,
	Vector2 animeSize,
	int animeRow)
	: Projectile(renderer, spritePath, position, direction, speed, damage, size, isFromPlayer, animeSize, animeRow)
{
	SetupAnimation(animeSize.x, animeSize.y);
	m_anim.PlayAnimation(animeRow, 4, 0.07f);
}

void HomingProjectile::findTarget(std::vector<Entity*> entities)
{
	if (entities.empty()) {
		return;
	}

	Vector2 currentPos = GetPosition();
	Vector2 closestPos = entities[0]->GetPosition();

	float minDiffX = closestPos.x - currentPos.x;
	float minDiffY = closestPos.y - currentPos.y;
	float minDistanceSq = (minDiffX * minDiffX) + (minDiffY * minDiffY); // Calcule distance entre enemi et projectile

	for (size_t i = 1; i < entities.size(); i++) {
		Vector2 pos = entities[i]->GetPosition();
		float diffX = pos.x - currentPos.x;
		float diffY = pos.y - currentPos.y;
		float distanceSq = (diffX * diffX) + (diffY * diffY); // Recalcule distance avec un autre enemi

		if (distanceSq < minDistanceSq) {
			minDistanceSq = distanceSq;
			closestPos = pos;
		}
	}

	//verification de la differance de distances
	Vector2 dir = { closestPos.x - currentPos.x, closestPos.y - currentPos.y }; 
	float length = std::sqrt((dir.x * dir.x) + (dir.y * dir.y));

	if (length > 0.0f) {
		// Met à jour directement le m_direction de Projectile
		m_direction = dir / length;
	}
}
