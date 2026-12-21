#include "HomingProjectile.h"
#include "Enemy.h"
#include <cmath>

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

void HomingProjectile::findTarget(const std::vector<Enemy*>& enemies)
{
	const Vector2 position = GetPosition();

	// Cherche la position la plus proche seulement si le missile n'a pas de cible
	if (m_targetIndex == -1) {
		float closestDistance = 0.0f;
		for (int i = 0; i < enemies.size(); ++i) {
			const Vector2 offset = enemies[i]->GetPosition() - position;
			const float distance = Vector2::Dot(offset, offset);
			if (m_targetIndex == -1 || distance < closestDistance) {
				m_targetIndex = i;
				closestDistance = distance;
			}
		}
	}

	// garde la direction actuelle
	if (m_targetIndex == -1) {
		return;
	}

	const Vector2 offset = enemies[m_targetIndex]->GetPosition() - position;
	if (offset != Vector2{}) {
		m_direction = offset.Normalized();
		m_angle = std::atan2f(offset.y, offset.x) * (180.0f / SDL_PI_F);
	}
}

void HomingProjectile::OnEnemyRemoved(int index)
{
	if (m_targetIndex == index) {
		m_targetIndex = -1;
	} else if (m_targetIndex > index) {
		--m_targetIndex; // La même cible a reculé d'une case dans le vecteur
	}
}

void HomingProjectile::Draw(SDL_Renderer* renderer) const
{
	SDL_RenderTextureRotated(renderer, m_sprite.m_sprite, &m_sprite.m_srcRect, &m_sprite.m_dstRect, m_angle, nullptr, m_flip);
}