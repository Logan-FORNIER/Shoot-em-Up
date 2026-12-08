#pragma once

struct Vector2
{
	float x;
	float y;

	Vector2 operator+(const Vector2& v) { return { x + v.x, y + v.y }; }

	Vector2 operator-(const Vector2& v) { return { x - v.x, y - v.y }; }

	Vector2 operator*(const Vector2& v) { return { x * v.x, y * v.y }; }

	Vector2 operator/(const Vector2& v) { return { x / v.x, y / v.y }; }

	bool operator==(const Vector2& v) const { return x == v.x && y == v.y; }

	bool operator!=(const Vector2& v) const { return !(*this == v); }

	bool operator<(const Vector2& v) const { return x < v.x && y < v.y; }

	bool operator>(const Vector2& v) const { return x > v.x && y > v.y; }

	bool operator<=(const Vector2& v) const { return x <= v.x && y <= v.y; }

	bool operator>=(const Vector2& v) const { return x >= v.x && y >= v.y; }

	float GetDistance() const;

	static float Dot(const Vector2 v1, const Vector2 v2);

};

