#include "Sprite.h"

Sprite::Sprite(SDL_Renderer* renderer, const char* path, Vector2 size)
{

	SDL_Surface* surface = SDL_LoadPNG(path);
	m_sprite = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_DestroySurface(surface);

	if (m_sprite) {
		SDL_SetTextureScaleMode(m_sprite, SDL_SCALEMODE_NEAREST);
	}

	m_dstRect.w = size.x;
	m_dstRect.h = size.y;

}

Sprite::~Sprite()
{
	if (m_sprite) {
		SDL_DestroyTexture(m_sprite);
		m_sprite = nullptr;
	}
}

void Sprite::SetPosition(Vector2 newPos)
{
	m_dstRect.x = newPos.x;
	m_dstRect.y = newPos.y;
}

void Sprite::Draw(SDL_Renderer* renderer, SDL_FlipMode flip) const
{
	if (!m_sprite) { return; }

	SDL_RenderTextureRotated(renderer, m_sprite, &m_srcRect, &m_dstRect, 0.0, nullptr, flip);
}