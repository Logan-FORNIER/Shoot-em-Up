#pragma once
#include <SDL3/SDL.h>
#include "Vector2.h"

class Sprite
{
public:
	SDL_Texture* m_sprite = nullptr;
	SDL_FRect m_srcRect = { 0.0f, 0.0f, 96.0f, 48.0f };
	SDL_FRect m_dstRect = { 0.0f, 0.0f, 32.0f, 32.0f };

	Sprite(SDL_Renderer* renderer, const char* path, Vector2 size);

	~Sprite();

	void SetPosition(Vector2 newPos);
	void Draw(SDL_Renderer* renderer, SDL_FlipMode flip = SDL_FLIP_NONE) const;
};