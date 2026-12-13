#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <cmath>
#include <string>
#include "Config.h"

#include "Vector2.h"

struct ParallaxLayer {
    SDL_Texture* parallaxTexture = nullptr;
    float speedFactor = 0.0f;
    float parallaxWidth = 0.0f;
    float ParallaxHeight = 0.0f;
    float offsetX = 0.0f;
};

struct Parallax
{
    std::vector<ParallaxLayer> layers;

    void AddLayers(SDL_Renderer* renderer, const char* pngpath, float speedFactor);

    void RenderParallax(SDL_Renderer* renderer, float deltaTime, Vector2 screenSize);

    void DestroyParallax();
};

