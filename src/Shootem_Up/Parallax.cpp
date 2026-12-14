#include "Parallax.h"

void Parallax::AddLayers(SDL_Renderer *renderer, const char *pngpath,
                         float speedFactor) {
  SDL_Surface *surface = SDL_LoadPNG(pngpath);
  if (!surface) {
    SDL_Log("Could not load %s: %s", pngpath, SDL_GetError());
    return;
  }

  const float width = static_cast<float>(surface->w);
  const float height = static_cast<float>(surface->h);
  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_DestroySurface(surface);
  if (!texture) {
    SDL_Log("Could not create texture for %s: %s", pngpath, SDL_GetError());
    return;
  }

  layers.push_back({texture, speedFactor, width, height});
}

void Parallax::RenderParallax(SDL_Renderer *renderer, float deltaTime,
                              Vector2 screenSize) {
  if (screenSize.x <= 0.0f || screenSize.y <= 0.0f) {
    return;
  }

  constexpr float scrollSpeed = 100.0f;
  for (ParallaxLayer &layer : layers) {
    const float scaleH = screenSize.y / layer.ParallaxHeight;
    const float scaleW = layer.parallaxWidth * scaleH;
    layer.offsetX = std::fmod(
        layer.offsetX + scrollSpeed * layer.speedFactor * deltaTime, scaleW);
    if (layer.offsetX < 0.0f) {
      layer.offsetX += scaleW;
    }

    float startPositionX = -layer.offsetX;

    while (startPositionX < screenSize.x) // bouge parallax
    {
      SDL_FRect destRect = {startPositionX, 0.f, scaleW, screenSize.y};
      SDL_RenderTexture(renderer, layer.parallaxTexture, nullptr, &destRect);
      startPositionX += scaleW;
    }
  }
}

void Parallax::DestroyParallax() {
  for (size_t i = 0; i < layers.size(); i++) {
    if (layers[i].parallaxTexture) {
      SDL_DestroyTexture(layers[i].parallaxTexture);
      layers[i].parallaxTexture = nullptr;
    }
  }
  layers.clear();
}
