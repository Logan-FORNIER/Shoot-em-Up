#include "Attack.h"
#include "Projectile.h"
#include "Entity.h"

void Attack::ChargedArc(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles, const char* spritePath, Vector2 spawnPos, float speed, int damage, Vector2 size, bool isFromPlayer, Vector2 animeSize, int animeRow, int count) {
	float stepDeg = 15.0f;
	float startDeg = -((count - 1) * stepDeg) / 2.0f;

	for (int i = 0; i < count; i++) {
		float angleDeg = startDeg + i * stepDeg;
		float angleRad = angleDeg * (SDL_PI_F / 180.0f);

		Vector2 dir = { -SDL_cosf(angleRad), SDL_sinf(angleRad) };

		Projectile* proj = new Projectile(renderer, spritePath, spawnPos, dir, speed, damage, size, isFromPlayer, animeSize, animeRow);

		projectiles.push_back(proj);
	}
}

bool Attack::OnContact(Entity& entity, Entity& target, int damage) {
	if (entity.Intersects(target) == true) {
		if (damage > 0) {
			target.TakeDamage(damage);
		}
		return true;
	}
	else {
		return false;
	}
}

Projectile* Attack::Shot(SDL_Renderer* renderer, const char* spritePath, Vector2 spawnPos, Vector2 direction, float speed, int damage, Vector2 size, bool isFromPlayer, Vector2 animeSize, int animeRow) {
	Projectile* proj = new Projectile(renderer, spritePath, spawnPos, direction, speed, damage, size, isFromPlayer, animeSize, animeRow);

	return proj;
}