#pragma once

struct Vector2
{
	float X;
	float Y;

	Vector2 operator+(const Vector2& v) { return { X + v.X, Y + v.Y }; }

	Vector2 operator-(const Vector2& v) { return { X - v.X, Y - v.Y }; }

	Vector2 operator*(const Vector2& v) { return { X * v.X, Y * v.Y }; }

	Vector2 operator/(const Vector2& v) { return { X / v.X, Y / v.Y }; }

	bool operator==(const Vector2& v) const { return X == v.X && Y == v.Y; }

	bool operator!=(const Vector2& v) const { return !(*this == v); }

	bool operator<(const Vector2& v) const { return X < v.X && Y < v.Y; }

	bool operator>(const Vector2& v) const { return X > v.X && Y > v.Y; }

	bool operator<=(const Vector2& v) const { return X <= v.X && Y <= v.Y; }

	bool operator>=(const Vector2& v) const { return X >= v.X && Y >= v.Y; }

};

