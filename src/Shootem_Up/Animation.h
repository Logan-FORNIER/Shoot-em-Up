#pragma once
#include <SDL3/SDL.h>

struct Animation
{
	int row = 0;
	int frameCount = 1;
	int currentFrame = 0;
	float frameDuration = 0.1f;
	float timer = 0.0f;
	float frameWidth = 32.0f;
	float frameHeight = 32.0f;

	bool isAnimationPlaying = false;
	bool loop = true;

	void UpdateAnimation(float deltatime, SDL_FRect& srcRect);

	void PlayAnimation(int newRow, int newFrameCount,
		float newDuration = 0.1f, bool newLoop = true);
};

