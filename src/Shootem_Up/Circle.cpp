#include "pch.h"
#include "Circle.h"

#define PRECISION 50

void Circle::Draw(SDL_Renderer* renderer)
{
	SDL_SetRenderDrawColor(renderer, m_color.r, m_color.g, m_color.b, m_color.a);

	float portion = 2 * SDL_PI_F / PRECISION;
	float radius = GetRadius();

	Vector2 center = GetPosition();

	for (int i = 0; i < PRECISION; ++i)
	{
		Vector2 p1 = { SDL_cosf(i * portion), SDL_sinf(i * portion) };
		p1 = p1 * radius + center;

		Vector2 p2 = { SDL_cosf((i + 1) * portion), SDL_sinf((i + 1) * portion) };
		p2 = p2 * radius + center;

		SDL_RenderLine(renderer, p1.x, p1.y, p2.x, p2.y);
	}
}

bool Intersects(const Circle* c1, const Circle* c2)
{
	Vector2 translation = c1->GetPosition() - c2->GetPosition();

	float distance = translation.GetDistance();
	float radius = c1->GetRadius() + c2->GetRadius();

	return distance <= radius;
}
