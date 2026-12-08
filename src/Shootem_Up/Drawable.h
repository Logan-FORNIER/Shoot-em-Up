#pragma once

#include "Vector2.h"
#include "Color.h"
#include <SDL3/SDL.h>

class Drawable
{
protected:
	Vector2 m_position;
	Vector2 m_size;
	Color m_color;

public:
	Drawable(Vector2 size, Color color);
	void SetColor(Color color);
	void SetPosition(Vector2 position, Vector2 anchor = { 0.5f, 0.5f });
	Vector2 GetPosition(Vector2 anchor = { 0.5f, 0.5f }) const;
	void Move(Vector2 translation);

	const Vector2& GetSize() const { return m_size; }

	virtual void Draw(SDL_Renderer* renderer) = 0;
};

