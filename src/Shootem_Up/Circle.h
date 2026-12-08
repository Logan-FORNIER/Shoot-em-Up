#pragma once

#include "Drawable.h"

class Circle : public Drawable
{
public:
	Circle(float radius, Color color = { 255,255,255,255 })
		: Drawable({ radius * 2, radius * 2 }, color) {
	};

	float GetRadius() const { return m_size.x / 2; }

	void Draw(SDL_Renderer* renderer) override;
};

bool Intersects(const Circle* c1, const Circle* c2);

