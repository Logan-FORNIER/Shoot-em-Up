#include "Animation.h"

void Animation::UpdateAnimation(float deltatime, SDL_FRect& srcRect)
{
	if (frameCount <= 1) { return; }

	timer += deltatime;
	if (timer >= frameDuration)
	{
		timer -= frameDuration;
		currentFrame = (currentFrame + 1) % frameCount;
	}

	srcRect.x = currentFrame * frameWidth;
	srcRect.y = row * frameHeight;
	srcRect.w = frameWidth;
	srcRect.h = frameHeight;
}

void Animation::PlayAnimation(int newRow, int newFrameCount, float newDuration)
{
	if (row == newRow && frameCount == newFrameCount) { return; }

	row = newRow;
	frameCount = newFrameCount;
	frameDuration = newDuration;
	currentFrame = 0;
	timer = 0.0f;

}
