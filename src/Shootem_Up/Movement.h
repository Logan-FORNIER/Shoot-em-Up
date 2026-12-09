#pragma once
#include "Vector2.h"

class Movement
{
private:
	float m_speed;

	Vector2 m_position;

public:
	Movement(float speed, Vector2 position) : m_speed(speed), m_position(position) {}
	
	virtual ~Movement() = 0;

	virtual void Move(Vector2 direction = {0.f, 0.f}, float deltaTime );

	void SetPosition(Vector2 newPos);

	float GetSpeed() const { return m_speed; }
	Vector2 GetPosition() const { return m_position; }
};