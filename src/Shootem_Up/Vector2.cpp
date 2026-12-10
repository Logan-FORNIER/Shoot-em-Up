#include "Vector2.h"
#include <cmath>

float Vector2::Length() const
{
	return std::sqrt(x * x + y * y);
}

Vector2 Vector2::Normalized() const
{
	float len = Length();
	if (len <= 0.0f) {
		return { 0.0f, 0.0f };
	}
	return { x / len, y / len };
}

float Vector2::Dot(const Vector2& v1, const Vector2& v2)
{
	return v1.x * v2.x + v1.y * v2.y;
}
