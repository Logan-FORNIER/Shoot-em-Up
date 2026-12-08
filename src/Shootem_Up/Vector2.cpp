#include "pch.h"
#include "Vector2.h"
#include <cmath>

float Vector2::GetDistance() const
{
	return std::sqrt(x * x + y * y);
}

float Vector2::Dot(const Vector2& v1, const Vector2& v2)
{
	return v1.x * v2.x + v1.y * v2.y;
}