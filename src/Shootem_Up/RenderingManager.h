#pragma once
#include "Parallax.h"
#include "Config.h"
#include "Sprite.h"
#include <SDL3_ttf/SDL_ttf.h>

class RenderingManager {
private:
	SDL_Window* m_window = nullptr;
	SDL_Renderer* m_renderer = nullptr;

	Sprite* m_life = nullptr;

	float m_width = 0.0f;
	float m_height = 0.0f;

	Parallax m_parallax;

	TTF_TextEngine* m_textEngine = nullptr;
	TTF_Font* m_titleFont = nullptr;
	TTF_Font* m_subtitleFont = nullptr;
	TTF_Text* m_titleText = nullptr;
	TTF_Text* m_startText = nullptr;
	TTF_Text* m_gameOverText = nullptr;
	TTF_Text* m_quitText = nullptr;
	TTF_Text* m_victoryText = nullptr;

	void DrawCenteredText(TTF_Text* text, float posY);

public:
	RenderingManager() = default;
	~RenderingManager();

	bool Init(const Config& config);
	void Clear();
	void DrawBackground(float deltaTime);
	void DrawStartScreen(float timeSeconds);
	void DrawGameOverScreen(float timeSeconds);
	void DrawVictoryScreen(float timeSecond);
	void DrawPlayerHealth(int hp);
	void Present() { SDL_RenderPresent(m_renderer); }
	void Shutdown();

	SDL_Renderer* GetRenderer() const { return m_renderer; }
	SDL_Window* GetWindow() const { return m_window; }
	float GetWidth() const { return m_width; }
	float GetHeight() const { return m_height; }
};
