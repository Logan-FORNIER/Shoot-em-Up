#pragma once
#include "Entity.h"

class Player : public Entity
{
private:
	SDL_Texture* m_playerTexture;

public:
	Player(SDL_Renderer* renderer, const char* path, int health, float speed) : Entity(health, speed) {}
};

