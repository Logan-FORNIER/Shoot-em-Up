#include "Parallax.h"

void Parallax::AddLayers(SDL_Renderer* renderer, const char* pngpath, float speedFactor)
{
	SDL_Surface* surface = SDL_LoadPNG(pngpath);
	
	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_DestroySurface(surface);
}

void Parallax::RenderParallax(SDL_Renderer* renderer, float camX, Vector2 screenSize)
{
	for (size_t i = 0; i < layers.size(); i++)
	{
		const ParallaxLayer& layer = layers[i];

		float scaleH = screenSize.y / layer.ParallaxHeight;
		float scaleW = layer.parallaxWidth * scaleH;

		float offsetX = std::fmod(camX * layer.speedFactor, scaleW);
		
		float startPositionX = -offsetX;

		while (startPositionX < screenSize.x)
		{
			SDL_FRect destRect = { startPositionX, 0.f, scaleW, scaleH };
			SDL_RenderTexture(renderer, layer.parallaxTexture, nullptr, &destRect);
			startPositionX += scaleW;
		}
	}
}

void Parallax::DestroyParallax()
{
	for (size_t i = 0; i < layers.size(); i++)
	{
		if (layers[i].parallaxTexture)
		{
			SDL_DestroyTexture(layers[i].parallaxTexture);
			layers[i].parallaxTexture = nullptr;
		}
	}
	layers.clear();
}
