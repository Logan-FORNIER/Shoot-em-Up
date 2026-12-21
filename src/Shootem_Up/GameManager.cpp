#include <SDL3/SDL.h>
#include <iostream>
#include <fstream>
#include "GameManager.h"
#include "InputManager.h"

GameManager::~GameManager()
{
	delete m_player;
	delete m_level;

	for (Enemy* enemy : m_enemies) {
		delete enemy;
	}
	for (Obstacle* obstacle : m_obstacles) {
		delete obstacle;
	}
	for (Projectile* proj : m_projectiles) {
		delete proj;
	}
	for (HomingProjectile* hProj : m_homingProjectiles)
	{
		delete hProj;
	}

	m_audio.Shutdown();
}

/*

	UPDATE FUNCTION

*/

void GameManager::Update(RenderingManager& rm, const Config& config, float deltaTime) {
	switch (m_state)
	{
	case GameState::Menu:
		UpdateMenu(rm, deltaTime);
		break;
	case GameState::Playing:
		UpdateRun(rm, config, deltaTime);
		break;
	case GameState::Pause:
		UpdatePause(rm, config);
		break;
	case GameState::Options:
		UpdateOptions(rm);
		break;
	case GameState::GameOver:
		UpdateGameOver(rm,  deltaTime);
		break;
	case GameState::Victory:
		UpdateVictory(rm, deltaTime);
		break;
	case GameState::Credit:
		UpdateCredit(rm, config, deltaTime);
		break;
	default:
		break;
	}
}

void GameManager::UpdateMenu(RenderingManager& rm, float deltaTime) {
	InputManager& input = InputManager::Instance();
	textTimer += deltaTime;
	if (input.IsKeyDown(SDL_SCANCODE_SPACE) || input.IsKeyDown(SDL_SCANCODE_RETURN)) { // start/exit
		m_state = GameState::Playing;
	}
	rm.Clear();
	rm.DrawBackground(deltaTime);
	rm.DrawStartScreen(textTimer);
	rm.Present();
}

void GameManager::UpdateRun(RenderingManager& rm, const Config& config, float deltaTime) {
	InputManager& input = InputManager::Instance();
	SDL_Renderer* renderer = rm.GetRenderer();
	
	if (input.IsKeyPressed(SDL_SCANCODE_P) || input.IsKeyPressed(SDL_SCANCODE_ESCAPE)) {
		m_pauseSelection = 0;
		m_audio.PauseMusic();
		m_state = GameState::Pause;
		return;
	}

	// Chaque colonne du fichier correspond à une vague
	if (!m_player->IsDead() && m_level && m_nextColumn < m_level->GetWidth()) {
		m_timeUntilNextColumn -= deltaTime;
		if (m_timeUntilNextColumn <= 0.0f) {
			bool waitForEnemies = false;

			if (!m_enemies.empty()) {
				for (std::size_t row = 0; row < m_level->GetHeight(); ++row) {
					if (m_level->GetCell(m_nextColumn, row) == Tile::Boss) {
						waitForEnemies = true;
						break;
					}
				}
			}

			if (!waitForEnemies) {
				SpawnEntitiesFromLevel(renderer, config, rm.GetWidth(), rm.GetHeight(), m_nextColumn);
				++m_nextColumn;
				m_timeUntilNextColumn = 1.0f;
			}
		}
	}

	if (!m_player->IsDead()) {
		m_player->Input(rm.GetWidth(), rm.GetHeight(), deltaTime);

		if (input.IsMouseButtonDown(SDL_BUTTON_LEFT)) {
			if (Projectile* proj = m_player->TryShoot(renderer)) { //tir normal
				m_projectiles.push_back(proj);
				m_audio.PlaySfx(SoundId::Shoot);
			}
		}
		if (input.IsMouseButtonDown(SDL_BUTTON_RIGHT)) {
			if (HomingProjectile* missile = m_player->TryShootHoming(renderer)) { //tir guidée
				m_homingProjectiles.push_back(missile);
				m_audio.PlaySfx(SoundId::Missile);
			}
		}
	}

	m_player->Update(deltaTime);
	UpdateEnemies(renderer, deltaTime);
	UpdateObstacles(rm, deltaTime);
	UpdateProjectiles(rm, deltaTime);
	Render(rm, deltaTime);

	if (m_player->IsDead() && !m_player->GetIsAnimationPlaying()) {
		textTimer = 0.0f;
		m_state = GameState::GameOver;
	}

	// Attend la dernière vague et la disparition de tous les ennemis avant la victoire
	if (m_level && m_level->GetWidth() > 0 && m_nextColumn == m_level->GetWidth() &&
		m_enemies.empty() && !m_player->IsDead()) {
		textTimer = 0.0f;
		m_state = GameState::Victory;
	}
}

void GameManager::UpdateGameOver(RenderingManager& rm, float deltaTime) {
	textTimer += deltaTime;

	rm.Clear();
	rm.DrawBackground(deltaTime);
	rm.DrawGameOverScreen(textTimer);
	rm.DrawPlayerScore(m_deadEnemy);

	if (textTimer >= 5) {
		textTimer = 0.f;
		m_state = GameState::Credit;
	}

	rm.Present();
}

void GameManager::UpdateVictory(RenderingManager& rm, float deltaTime) {
	textTimer += deltaTime;

	rm.Clear();
	rm.DrawBackground(deltaTime);
	rm.DrawVictoryScreen(textTimer);
	rm.DrawPlayerScore(m_deadEnemy);

	if (textTimer >= 5) {
		textTimer = 0.f;
		m_state = GameState::Credit;
	}

	rm.Present();
}

void GameManager::UpdateCredit(RenderingManager& rm, const Config& config, float deltaTime) {
	InputManager& input = InputManager::Instance();
	textTimer += deltaTime;

	if (input.IsKeyDown(SDL_SCANCODE_R)) {
		Initialize(rm, config);
		textTimer = 0.0f;
		m_state = GameState::Playing;
	}
	if (input.IsKeyPressed(SDL_SCANCODE_ESCAPE)) {
		m_isRunning = false;
	}

	rm.Clear();
	rm.DrawBackground(deltaTime);
	rm.DrawCreditsScreen(textTimer, deltaTime);
	rm.Present();
}

void GameManager::UpdatePause(RenderingManager& rm, const Config& config)
{
	InputManager& input = InputManager::Instance();
	const int optionCount = 4;

	if (input.IsKeyPressed(SDL_SCANCODE_P) || input.IsKeyPressed(SDL_SCANCODE_ESCAPE)) {
		m_audio.ResumeMusic();
		m_state = GameState::Playing;
		return;
	}

	if (input.IsKeyPressed(SDL_SCANCODE_W) || input.IsKeyPressed(SDL_SCANCODE_UP)) {
		m_pauseSelection--;
		if (m_pauseSelection < 0) {
			m_pauseSelection = optionCount - 1;
		}
	}
	if (input.IsKeyPressed(SDL_SCANCODE_S) || input.IsKeyPressed(SDL_SCANCODE_DOWN)) {
		m_pauseSelection++;
		if (m_pauseSelection >= optionCount) {
			m_pauseSelection = 0;
		}
	}

	if (input.IsKeyPressed(SDL_SCANCODE_RETURN) || input.IsKeyPressed(SDL_SCANCODE_SPACE)) {
		if (m_pauseSelection == 0) {
			m_audio.ResumeMusic();
			m_state = GameState::Playing;
		}
		else if (m_pauseSelection == 1) {
			m_optionsSelection = 0;
			m_state = GameState::Options;
		}
		else if (m_pauseSelection == 2) {
			Initialize(rm, config);
			m_pauseSelection = 0;
			m_state = GameState::Playing;
		}
		else if (m_pauseSelection == 3) {
			m_isRunning = false;
		}
		return;
	}

	Render(rm, 0.0f, false);
	rm.DrawPauseScreen(m_pauseSelection);
	rm.Present();
}

void GameManager::UpdateOptions(RenderingManager& rm)
{
	InputManager& input = InputManager::Instance();
	const int optionCount = 3;

	if (input.IsKeyPressed(SDL_SCANCODE_P) || input.IsKeyPressed(SDL_SCANCODE_ESCAPE)) {
		m_state = GameState::Pause;
		return;
	}

	if (input.IsKeyPressed(SDL_SCANCODE_W) || input.IsKeyPressed(SDL_SCANCODE_UP)) {
		m_optionsSelection--;
		if (m_optionsSelection < 0) {
			m_optionsSelection = optionCount - 1;
		}
	}
	if (input.IsKeyPressed(SDL_SCANCODE_S) || input.IsKeyPressed(SDL_SCANCODE_DOWN)) {
		m_optionsSelection++;
		if (m_optionsSelection >= optionCount) {
			m_optionsSelection = 0;
		}
	}

	if (input.IsKeyPressed(SDL_SCANCODE_A) || input.IsKeyPressed(SDL_SCANCODE_LEFT)) {
		if (m_optionsSelection == 0) {
			m_audio.SetMusicVolume(m_audio.GetMusicVolume() - 0.1f);
		}
		else if (m_optionsSelection == 1) {
			m_audio.SetSfxVolume(m_audio.GetSfxVolume() - 0.1f);
			m_audio.PlaySfx(SoundId::Hit);
		}
	}
	if (input.IsKeyPressed(SDL_SCANCODE_D) || input.IsKeyPressed(SDL_SCANCODE_RIGHT)) {
		if (m_optionsSelection == 0) {
			m_audio.SetMusicVolume(m_audio.GetMusicVolume() + 0.1f);
		}
		else if (m_optionsSelection == 1) {
			m_audio.SetSfxVolume(m_audio.GetSfxVolume() + 0.1f);
			m_audio.PlaySfx(SoundId::Hit);
		}
	}

	if (input.IsKeyPressed(SDL_SCANCODE_RETURN) || input.IsKeyPressed(SDL_SCANCODE_SPACE)) {
		if (m_optionsSelection == 2) {
			m_state = GameState::Pause;
			return;
		}
	}

	Render(rm, 0.0f, false);
	rm.DrawOptionsScreen(m_optionsSelection, m_audio.GetMusicVolume(), m_audio.GetSfxVolume());
	rm.Present();
}

/*

	INITIALIZE FUNCTION

*/

void GameManager::Initialize(RenderingManager& rm, const Config& config)
{
	delete m_player;
	m_player = nullptr;
	delete m_level;
	m_level = nullptr;

	m_boss = nullptr;

	for (Enemy* enemy : m_enemies) {
		delete enemy;
	}
	for (Obstacle* obstacle : m_obstacles) {
		delete obstacle;
	}
	for (Projectile* proj : m_projectiles) {
		delete proj;
	}
	for (HomingProjectile* hProj : m_homingProjectiles)
	{
		delete hProj;
	}

	m_enemies.clear();
	m_obstacles.clear();
	m_projectiles.clear();
	m_homingProjectiles.clear();

	m_deadEnemy = 0;
	m_nextColumn = 0;
	m_timeUntilNextColumn = 0.0f;

	Vector2 center = { rm.GetWidth() * 0.5f, rm.GetHeight() * 0.5f };
	m_player = new Player(rm.GetRenderer(), config, center, rm.GetHeight());

	std::ifstream levelFile(config.GetString("LEVEL_PATH", "../../config/level.txt"));
	if (levelFile.is_open()) {
		m_level = new Level(levelFile);
	}
	else {
		std::cout << "Le fichier Level n'a pas pu s'ouvrir veuillez mettre a jour le LEVEL_PATH" << std::endl;
		m_isRunning = false;
		return;
	}

	if (!m_audioInitialized) {
		m_audioInitialized = m_audio.Init(config);
		if (m_audioInitialized) {
			m_audio.PlayMusic(SoundId::Bgm);
		}
	}
	else {
		m_audio.ResumeMusic();
	}

	m_isRunning = true;
}

/*

	RUN FUNCTION && OTHER

*/

void GameManager::Run(RenderingManager& rm, const Config& config)
{
	int msTarget = config.GetInt("MS_TARGET", 16);
	float deltaTime = msTarget / 1000.0f;
	InputManager& input = InputManager::Instance();
	m_nextColumn = 0;
	m_timeUntilNextColumn = 0.0f;

	while (m_isRunning) {
		Uint64 start = SDL_GetTicks();

		input.Update();
		if (input.IsQuitRequested()) {
			m_isRunning = false;
			break;
		}

		Update(rm, config, deltaTime);

		Uint64 elapsed = SDL_GetTicks() - start;
		if (elapsed < msTarget) {
			SDL_Delay(static_cast<Uint32>(msTarget - elapsed));
			deltaTime = msTarget / 1000.0f;
		}
		else {
			deltaTime = elapsed / 1000.0f;
		}
	}

	m_audio.Shutdown();
	m_audioInitialized = false;
}

void GameManager::UpdateEnemies(SDL_Renderer* renderer, float deltaTime)
{
	for (int i = 0; i < m_enemies.size(); ) {
		Enemy* enemy = m_enemies[i];
		enemy->Update(deltaTime, m_player->GetPosition());

		if (!m_player->IsDead()) {
			if (Projectile* proj = enemy->TryShoot(renderer)) {
				m_projectiles.push_back(proj);
			}

			enemy->TryShootArc(renderer, m_projectiles);
			enemy->TryShootPhase2(renderer, m_projectiles);

			if (enemy->Intersects(*m_player)) {
				if (enemy->GetContactDamage() > 0) {
					m_player->TakeDamage(enemy->GetContactDamage());
				}
				enemy->TakeDamage(enemy->GetCurrentHealth());
				m_audio.PlaySfx(SoundId::Explosion);
			}
		}

		if (enemy->IsDead() && !enemy->GetIsAnimationPlaying()) {
			m_deadEnemy++;
			// Met à jour les indices des cibles avant de retirer l'ennemi
			for (HomingProjectile* missile : m_homingProjectiles) {
				missile->OnEnemyRemoved(i);
			}
			if (enemy == m_boss) {
				m_boss = nullptr;
			}

			delete enemy;
			m_enemies.erase(m_enemies.begin() + i);
		}
		else {
			i++;
		}
	}
}

void GameManager::UpdateObstacles(RenderingManager& rm, float deltaTime)
{
	for (int i = 0; i < m_obstacles.size(); ) {
		Obstacle* obstacle = m_obstacles[i];
		obstacle->Update(deltaTime);

		// Applique les dégâts de contact si le joueur et l'obstacle sont encore actifs
		const bool hitPlayer = !obstacle->IsDead() &&
			!m_player->IsDead() && obstacle->Intersects(*m_player);
		if (hitPlayer) {
			m_player->TakeDamage(obstacle->GetContactDamage());
			if (m_player->IsDead()) {
				m_audio.PlaySfx(SoundId::Explosion);
			}
			else {
				m_audio.PlaySfx(SoundId::Hit);
			}
		}

		// Laisse entrer les obstacles qui arrivent par la droite
		const bool hasExited = obstacle->GetPosition().x <= rm.GetWidth() &&
			obstacle->IsOutOfScreen(rm.GetWidth(), rm.GetHeight());

		// Retire l'obstacle après un contact, une destruction ou une sortie
		if ((obstacle->IsDead() && !obstacle->GetIsAnimationPlaying()) || hitPlayer || hasExited) {
			delete obstacle;
			m_obstacles.erase(m_obstacles.begin() + i);
		} else {
			i++;
		}
	}
}

void GameManager::UpdateProjectiles(RenderingManager& rm, float deltaTime)
{
	for (int i = 0; i < m_projectiles.size(); ) {
		Projectile* proj = m_projectiles[i];
		proj->Update(deltaTime);

		if (CheckProjectileHit(*proj) || proj->IsOutOfScreen(rm.GetWidth(), rm.GetHeight())) {
			delete proj;
			m_projectiles.erase(m_projectiles.begin() + i);
		}
		else {
			i++;
		}
	}

	for (std::size_t i = 0; i < m_homingProjectiles.size();) {
		HomingProjectile* missile = m_homingProjectiles[i];
		missile->findTarget(m_enemies);
		missile->Update(deltaTime);

		if (CheckProjectileHit(*missile) ||
			missile->IsOutOfScreen(rm.GetWidth(), rm.GetHeight())) {
			delete missile;
			m_homingProjectiles.erase(m_homingProjectiles.begin() + i);
		} else {
			++i;
		}
	}
}

bool GameManager::CheckProjectileHit(Projectile& shot)
{
	if (shot.IsFromPlayer()) {
		for (Enemy* enemy : m_enemies) {
			if (!enemy->IsDead() && shot.Intersects(*enemy)) {
				shot.DamageTarget(*enemy);
				if (enemy->IsDead()) {
					m_audio.PlaySfx(SoundId::Explosion);
				}
				else {
					m_audio.PlaySfx(SoundId::Hit);
				}
				return true;
			}
		}

		for (Obstacle* obstacle : m_obstacles) {
			if (!obstacle->IsDead() && shot.Intersects(*obstacle)) {
				shot.DamageTarget(*obstacle);
				if (obstacle->IsDead()) {
					m_audio.PlaySfx(SoundId::Explosion);
				}
				else {
					m_audio.PlaySfx(SoundId::Hit);
				}
				return true;
			}
		}
	} else if (!m_player->IsDead() && shot.Intersects(*m_player)) {
		shot.DamageTarget(*m_player);
		if (m_player->IsDead()) {
			m_audio.PlaySfx(SoundId::Explosion);
		}
		else {
			m_audio.PlaySfx(SoundId::Hit);
		}
		return true;
	}

	return false;
}

void GameManager::Render(RenderingManager& rm, float deltaTime, bool present)
{
	SDL_Renderer* renderer = rm.GetRenderer();

	rm.Clear();
	rm.DrawBackground(deltaTime);

	for (const Obstacle* obstacle : m_obstacles) {
		obstacle->Draw(renderer);
	}
	for (const Enemy* enemy : m_enemies) {
		enemy->Draw(renderer);
	}
	for (const Projectile* proj : m_projectiles) {
		proj->Draw(renderer);
	}
	for (const HomingProjectile* hProj : m_homingProjectiles) {
		hProj->Draw(renderer);
	}

	if (m_boss != nullptr && !m_boss->IsDead()) {
		rm.DrawBossHealth(m_boss->GetCurrentHealth(), m_boss->GetMaxHp());
	}

	m_player->Draw(renderer);
	rm.DrawPlayerHealth(m_player->GetCurrentHealth());
	rm.DrawPlayerScore(m_deadEnemy);
	if (present) {
		rm.Present();
	}
}

void GameManager::SpawnEntitiesFromLevel(SDL_Renderer* renderer, const Config& config,
	float screenWidth, float screenHeight, std::size_t column)
{
	// Répartit les lignes du fichier sur toute la hauteur de l'écran
	const float rowHeight = screenHeight / static_cast<float>(m_level->GetHeight() +1);

	// Fait apparaître les entités 100 pixels au-delà du bord droit
	const float spawnX = screenWidth + 100.0f;

	for (std::size_t row = 0; row < m_level->GetHeight(); ++row) {
		const Tile tile = m_level->GetCell(column, row);
		const Vector2 position = {
			spawnX,
			(static_cast<float>(row) + 0.5f) * rowHeight
		};

		if (tile == Tile::EnemyHover) {
			m_enemies.push_back(new HoverEnemy(renderer, config, position, screenWidth, screenHeight));
		}
		else if (tile == Tile::EnemyKamikaze) {
			m_enemies.push_back(new KamikazeEnemy(renderer, config, position, screenHeight));
		}
		else if (tile == Tile::Boss) {
			m_boss = new Boss(renderer, config, position, screenWidth, screenHeight, m_enemies);
			m_enemies.push_back(m_boss);
		}
		else if (tile == Tile::Obstacle) {
			const float size = config.GetFloat("OBSTACLE_SIZE", 64.0f);
			m_obstacles.push_back(new Obstacle(renderer, config, position, { size, size }));
		}
	}
}
