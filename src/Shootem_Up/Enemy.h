#pragma once
#include "Entity.h"

class Enemy : public Entity
{
private:
	SDL_Texture* m_enemyTexture;

public:
	Enemy(SDL_Renderer* renderer, const char* path, int health, float speed) : Entity(health, speed) {}
};

