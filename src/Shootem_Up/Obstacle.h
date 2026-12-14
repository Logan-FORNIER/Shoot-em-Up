#pragma once
#include "Config.h"
#include "Entity.h"

class Obstacle : public Entity
{
private:
	double m_angle = 0.0;
	float m_spinSpeed;

public:
	Obstacle(SDL_Renderer* renderer, const Config& config, Vector2 position, Vector2 size);

	void Update(float deltaTime) override;
	void Draw(SDL_Renderer* renderer) const override;
	bool IsOffScreen() const;
};
