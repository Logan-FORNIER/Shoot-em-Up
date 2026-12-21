#pragma once
#include "Parallax.h"
#include "Config.h"
#include "Sprite.h"
#include "Animation.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>

class RenderingManager {
private:
	SDL_Window* m_window = nullptr;
	SDL_Renderer* m_renderer = nullptr;

	Sprite* m_life = nullptr;
	Sprite* m_score = nullptr;

	Sprite* m_healthBarBoss = nullptr;
	Sprite* m_healthFillBoss = nullptr;
	float m_bossBarWidth = 0.0f;

	Sprite* m_popCat = nullptr;
	Animation m_popCatAnim;

	float m_width = 0.0f;
	float m_height = 0.0f;

	Parallax m_parallax;

	TTF_TextEngine* m_textEngine = nullptr;
	TTF_Font* m_titleFont = nullptr;
	TTF_Font* m_subtitleFont = nullptr;
	TTF_Text* m_titleText = nullptr;
	TTF_Text* m_startText = nullptr;
	TTF_Text* m_gameOverText = nullptr;
	TTF_Text* m_restartText = nullptr;
	TTF_Text* m_quitText = nullptr;
	TTF_Text* m_orText = nullptr;
	TTF_Text* m_victoryText = nullptr;
	TTF_Text* m_scoreText = nullptr;
	TTF_Text* m_pauseTitleText = nullptr;
	TTF_Text* m_optionsTitleText = nullptr;

	std::vector<TTF_Text*> m_creditsText;
	std::vector<TTF_Text*> m_pauseOptionsText;
	std::vector<TTF_Text*> m_optionsItemsText;

	void DrawCenteredText(TTF_Text* text, float posY);

public:
	RenderingManager() {}
	~RenderingManager();

	bool Init(const Config& config);
	void Clear();
	void DrawBackground(float deltaTime);
	void DrawStartScreen(float timeSeconds);
	void DrawPauseScreen(int selectedOption = 0);
	void DrawOptionsScreen(int selectedOption, float musicVolume, float sfxVolume);
	void DrawGameOverScreen(float timeSeconds);
	void DrawVictoryScreen(float timeSecond);
	void DrawPlayerHealth(int hp);
	void DrawBossHealth(int hp, int maxHp);
	void DrawCreditsScreen(float timeSeconds, float deltaTime);
	void DrawPlayerScore(int ennemyDead);
	void Present() { SDL_RenderPresent(m_renderer); }
	void Shutdown();

	SDL_Renderer* GetRenderer() const { return m_renderer; }
	SDL_Window* GetWindow() const { return m_window; }
	float GetWidth() const { return m_width; }
	float GetHeight() const { return m_height; }
};
