#pragma once
#include <SDL3/SDL.h>
#include "Config.h"
#include "Entity.h"
#include "Vector2.h"

class Obstacle : public Entity
{
private:
	double m_angle = 0.0;
	float m_spinSpeed;
	int m_contactDamage;

public:
	Obstacle(SDL_Renderer* renderer, const Config& config, Vector2 position, Vector2 size);

	void Update(float deltaTime) override;
	void Draw(SDL_Renderer* renderer) const override;
	int GetContactDamage() const { return m_contactDamage; }
	void TakeDamage(int damage) override;
};
