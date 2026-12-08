#pragma once
#include "Entity.h"

class Obstacle : public Entity
{
private:
	SDL_Texture* m_oblstacleTexture;

public:
	Obstacle(SDL_Renderer* renderer, const char* path, int health, int speed) : Entity(health, speed) {}

};

