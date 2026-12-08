#pragma once
#include "Entity.h"

class Boss : public Entity
{
private:
	SDL_Texture* m_bossTexture;

public:
	Boss(SDL_Renderer* renderer, const char* path, int health, float speed) : Entity(health, speed) {}
};

