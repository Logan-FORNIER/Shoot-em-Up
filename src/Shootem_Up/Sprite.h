#pragma once
#include <SDL3/SDL.h>
#include "Vector2.h"

class Sprite
{
public:
	SDL_Texture* m_texture = nullptr;
	SDL_FRect m_srcRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	SDL_FRect m_dstRect = { 0.0f, 0.0f, 32.0f, 32.0f };

	Sprite(SDL_Renderer* renderer, const char* path, Vector2 size);
	~Sprite();

	// Empêche la copie accidentelle (qui détruirait la même SDL_Texture deux fois)
	Sprite(const Sprite&) = delete;
	Sprite& operator=(const Sprite&) = delete;

	void SetCenteredPosition(Vector2 center);
	void Draw(SDL_Renderer* renderer, SDL_FlipMode flip = SDL_FLIP_NONE) const;
};
