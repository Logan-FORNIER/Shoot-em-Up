#pragma once
#include "Config.h"
#include "Enemy.h"
#include "Entity.h"

enum class BossPhase
{
	Phase1,
	Phase2
};

class Boss : public Enemy
{
private:
	float m_stopX = 0.0f;
	float m_phase2DirectionY = 1.0f;
	float m_shootTimer = 0.0f;
	float m_shootCooldown = 0.0f;

	bool isCharging = false;
	bool isShoot = false;

	BossPhase m_currentPhase = BossPhase::Phase1;
	Vector2 m_phase2TargetPosition;
	float m_phase2ShotDelay = 0.0f;
	float m_phase2Cooldown = 0.0f;
	int m_phase2ShotsRemaining = 0;
	Vector2 m_phase2Direction;

	float m_ChargedShootHitBoxLeft;
	float m_ChargedShootHitBoxRight;
	float m_ChargedShootHitBoxTop;
	float m_ChargedShootHitBoxBottom;

	bool isShootArc = false;

	float m_DiagonalHitBoxLeft;
	float m_DiagonalHitBoxRight;
	float m_DiagonalHitBoxTop;
	float m_DiagonalHitBoxBottom;

	Animation m_chargeAnim;
	Sprite* m_chargeSprite = nullptr;

	std::string m_projectilePath;
	float m_projectileSpeed = 0.0f;
	int m_projectileDamage = 1;
	Vector2 m_projectileSize = { 150.0f, 150.0f };

	std::string m_projectileDiagonalPath;
	float m_projectileDiagonalSpeed = 0.0f;
	int m_projectileDiagonalDamage = 1;
	Vector2 m_projectileDiagonalSize = { 150.0f, 150.0f };

public:
	Boss(SDL_Renderer* renderer, const Config& config, Vector2 position, float screenWidth, float screenHeight);
	//~Boss() override;

	void Update(float deltaTime, Vector2 playerPos) override;
	void Draw(SDL_Renderer* renderer) const override;
	Projectile* TryShoot(SDL_Renderer* renderer) override;
	void TryShootArc(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles) override;

	void CheckPhaseAndChange();

	void TryShootPhase2(SDL_Renderer* renderer, std::vector<Projectile*>& projectiles) override;
	void MovePhase2(float deltaTime);

	void SpawnSawDrone();

	bool GetIsCharging() const { return isCharging; }
	bool GetIsShoot() const { return isShoot; }
};

