#pragma once
#include <SDL3/SDL.h>
#include "Vector2.h"
#include "Movement.h"
#include "Attack.h"

class Entity {
private:
    int m_maxHealth;
    int m_currentHealth;
    Vector2 m_size;

    Attack* m_attack = nullptr;
    Movement* m_movement = nullptr;
    SDL_Texture* m_texture = nullptr;

public:
    Entity(SDL_Renderer* renderer, const char* path, int health, float speed, Vector2 position, Vector2 size = { 50.f, 50.f })
        : m_maxHealth(health), m_currentHealth(health), m_size(size)
    {
        (void)renderer;
        (void)path;
        m_movement = new Movement(speed, position);
    }

    virtual ~Entity()
    {
        delete m_movement;
        delete m_attack;
    }

    void TakeDamage(int damage);
    void SetAttack(Attack* attack) { delete m_attack; m_attack = attack; }

    Vector2 GetSize() const { return m_size; }
    int GetCurrentHealth() const { return m_currentHealth; }
    Movement* GetMovement() const { return m_movement; }
    Attack* GetAttack() const { return m_attack; }
    SDL_Texture* GetTexture() const { return m_texture; }
};