#include "Sprite.h"

Sprite::Sprite(SDL_Renderer* renderer, const char* path, Vector2 size)
{
	SDL_Surface* surface = SDL_LoadPNG(path);
	if (surface) {
		m_texture = SDL_CreateTextureFromSurface(renderer, surface);
		SDL_DestroySurface(surface);
	}

	if (m_texture) {
		SDL_SetTextureScaleMode(m_texture, SDL_SCALEMODE_NEAREST);
	}
	else {
		SDL_Log("Impossible de charger le sprite '%s' : %s", path, SDL_GetError());
	}

	m_dstRect.w = size.x;
	m_dstRect.h = size.y;
}

Sprite::~Sprite()
{
	if (m_texture) {
		SDL_DestroyTexture(m_texture);
		m_texture = nullptr;
	}
}

void Sprite::SetCenteredPosition(Vector2 center)
{
	m_dstRect.x = center.x - m_dstRect.w * 0.5f;
	m_dstRect.y = center.y - m_dstRect.h * 0.5f;
}

void Sprite::Draw(SDL_Renderer* renderer, SDL_FlipMode flip) const
{
	if (!m_texture) {
		return;
	}

	const SDL_FRect* src = (m_srcRect.w > 0.0f && m_srcRect.h > 0.0f) ? &m_srcRect : nullptr;
	SDL_RenderTextureRotated(renderer, m_texture, src, &m_dstRect, 0.0, nullptr, flip);
}
