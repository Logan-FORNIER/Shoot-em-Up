#pragma once
class Entity
{
private:
	int maxHealth;
	int currentHealth;
	int speed;

public:

	virtual void TakeDamage(int damage);

};

