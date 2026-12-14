#include "Animation.h"

// Fait avancer l'animation et sélectionne l'image à afficher dans la planche de sprites.
void Animation::UpdateAnimation(float deltatime, SDL_FRect& srcRect)
{
	if (!isAnimationPlaying || frameCount <= 0) {
		return;
	}

	timer += deltatime;
	if (timer >= frameDuration)
	{
		timer -= frameDuration;
		if (currentFrame < frameCount - 1) {
			++currentFrame;
		} else if (loop) {
			currentFrame = 0;
		} else {
			isAnimationPlaying = false;
		}
	}

	srcRect.x = currentFrame * frameWidth;
	srcRect.y = row * frameHeight;
	srcRect.w = frameWidth;
	srcRect.h = frameHeight;
}

// Sélectionne une animation et la lance en boucle ou une seule fois.
void Animation::PlayAnimation(int newRow, int newFrameCount, float newDuration, bool newLoop)
{
	if (isAnimationPlaying && row == newRow &&
		frameCount == newFrameCount && loop == newLoop) {
		return;
	}

	row = newRow;
	frameCount = newFrameCount;
	frameDuration = newDuration;
	currentFrame = 0;
	timer = 0.0f;
	loop = newLoop;
	isAnimationPlaying = true;
}
