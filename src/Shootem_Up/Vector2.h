#pragma once

struct Vector2
{
	float x = 0.0f;
	float y = 0.0f;

	Vector2 operator+(const Vector2& v) const { return { x + v.x, y + v.y }; }
	Vector2 operator-(const Vector2& v) const { return { x - v.x, y - v.y }; }
	Vector2 operator*(const Vector2& v) const { return { x * v.x, y * v.y }; }
	Vector2 operator/(const Vector2& v) const { return { x / v.x, y / v.y }; }

	Vector2 operator*(float s) const { return { x * s, y * s }; }
	Vector2 operator/(float s) const { return { x / s, y / s }; }

	friend Vector2 operator*(float s, const Vector2& v) { return { v.x * s, v.y * s }; }

	bool operator==(const Vector2& v) const { return x == v.x && y == v.y; }
	bool operator!=(const Vector2& v) const { return !(*this == v); }
	bool operator<(const Vector2& v) const { return x < v.x && y < v.y; }
	bool operator>(const Vector2& v) const { return x > v.x && y > v.y; }
	bool operator<=(const Vector2& v) const { return x <= v.x && y <= v.y; }
	bool operator>=(const Vector2& v) const { return x >= v.x && y >= v.y; }

	float GetDistance() const;
	static float Dot(const Vector2& v1, const Vector2& v2);
};