#include "RenderingManager.h"
#include <iostream>

RenderingManager::~RenderingManager()
{
	Shutdown();
}

bool RenderingManager::Init(const Config& config)
{
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		std::cout << "Initilisation SDL impossible : " << SDL_GetError();
		return false;
	}

	const SDL_DisplayMode* mode = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
	if (!mode) {
		std::cout << "Mode d'affiche introuvable : " << SDL_GetError();
		SDL_Quit();
		return false;
	}

	m_width = static_cast<float>(mode->w);
	m_height = static_cast<float>(mode->h);

	// Creation d'une fenêtre de la taille de l'ecran
	if (!SDL_CreateWindowAndRenderer("ShootEm Up", mode->w, mode->h, 0, &m_window, &m_renderer)) {
		std::cout << "Creation fenetre/renderer impossible : " << SDL_GetError();
		SDL_Quit();
		return false;
	}

	//Ajout des layers du parallax
	m_parallax.AddLayers(m_renderer, config.GetString("PARALLAX_LAYER_1_PATH", "").c_str(), 0.2f);
	m_parallax.AddLayers(m_renderer, config.GetString("PARALLAX_LAYER_2_PATH", "").c_str(), 0.4f);
	m_parallax.AddLayers(m_renderer, config.GetString("PARALLAX_LAYER_3_PATH", "").c_str(), 0.7f);
	m_parallax.AddLayers(m_renderer, config.GetString("PARALLAX_LAYER_4_PATH", "").c_str(), 1.2f);

	TTF_Init();

	// Font des textes
	m_textEngine = TTF_CreateRendererTextEngine(m_renderer);
	m_titleFont = TTF_OpenFont("../../res/Shootem_Up/TitleFont/BrunoAceSC-Regular.ttf", 72.0f);
	m_subtitleFont = TTF_OpenFont("../../res/Shootem_Up/TitleFont/PressStart2P-Regular.ttf", 36.0f);

	m_titleText = TTF_CreateText(m_textEngine, m_titleFont, "SHOOT'EM UP", 0);
	TTF_SetTextColor(m_titleText, 255, 255, 255, 255);

	m_startText = TTF_CreateText(m_textEngine, m_subtitleFont, "PRESS SPACE TO START", 0);
	TTF_SetTextColor(m_startText, 255, 0, 0, 255);

	m_gameOverText = TTF_CreateText(m_textEngine, m_titleFont, "GAME OVER", 0);
	TTF_SetTextColor(m_gameOverText, 255, 0, 0, 255);

	m_victoryText = TTF_CreateText(m_textEngine, m_titleFont, "VICTORY", 0);
	TTF_SetTextColor(m_victoryText, 0, 255, 0, 255);

	m_scoreText = TTF_CreateText(m_textEngine, m_subtitleFont, "X", 0);
	TTF_SetTextColor(m_scoreText, 255, 255, 255, 255);

	m_restartText = TTF_CreateText(m_textEngine, m_subtitleFont, "PRESS R TO RESTART", 0);
	TTF_SetTextColor(m_restartText, 255, 0, 0, 255);

	m_quitText = TTF_CreateText(m_textEngine, m_subtitleFont, "PRESS ESC TO EXIT", 0);
	TTF_SetTextColor(m_quitText, 255, 0, 0, 255);

	m_orText = TTF_CreateText(m_textEngine, m_subtitleFont, "OR", 0);
	TTF_SetTextColor(m_orText, 255, 0, 0, 255);

	m_pauseTitleText = TTF_CreateText(m_textEngine, m_titleFont, "PAUSE", 0);
	TTF_SetTextColor(m_pauseTitleText, 255, 255, 255, 255);

	std::vector<const char*> pauseOptions = {
		"REPRENDRE",
		"OPTIONS",
		"RECOMMENCER",
		"QUITTER"
	};

	for (int i = 0; i < pauseOptions.size(); i++) {
		TTF_Text* optionText = TTF_CreateText(m_textEngine, m_subtitleFont, pauseOptions[i], 0);
		TTF_SetTextColor(optionText, 255, 255, 255, 255);
		m_pauseOptionsText.push_back(optionText);
	}

	m_optionsTitleText = TTF_CreateText(m_textEngine, m_titleFont, "OPTIONS", 0);
	TTF_SetTextColor(m_optionsTitleText, 255, 255, 255, 255);

	std::vector<const char*> optionsItems = {
		"MUSIQUE : < 50% >",
		"SFX : < 80% >",
		"RETOUR"
	};

	for (int i = 0; i < optionsItems.size(); i++) {
		TTF_Text* itemText = TTF_CreateText(m_textEngine, m_subtitleFont, optionsItems[i], 0);
		TTF_SetTextColor(itemText, 255, 255, 255, 255);
		m_optionsItemsText.push_back(itemText);
	}

	std::vector<const char*> lines = {
		"CREDITS",
		"DEV :",
		"Edouard Raphaël LAFFONT",
		"Logan FORNIER",
		"ASSET :",
		"Sci-Fi Starships by MEKAI GAMES",
		"2D Space Parallax Backgrounds by Groggy Goblin Games",
		"Bruno Ace SC by Astigmatic",
		"Press Start 2P by CodeMan38",
		"PopCat Christmas by XavierBFB",
		"SOURCE :",
		"itch.co",
		"Google Font",
		"MERCI D'AVOIR JOUE !"
	};

	for (int i = 0; i < lines.size(); i++) {
		TTF_Font* font = nullptr;

		if (i == 0) {
			font = m_titleFont;
		}
		else {
			font = m_subtitleFont;
		}

		TTF_Text* text = TTF_CreateText(m_textEngine, font, lines[i], 0);

		if (i == 0) {
			TTF_SetTextColor(text, 0, 0, 255, 255);
		}
		else {
			TTF_SetTextColor(text, 255, 255, 255, 255);
		}

		m_creditsText.push_back(text);
	}

	// Calcul Scores
	float lifeH = m_height * 0.05f;
	float lifeW = lifeH * (12.0f / 14.0f);

	float bossLifeH = m_height * 0.05f;
	m_bossBarWidth = bossLifeH * (101.0f / 15.0f);

	float scoreH = m_height * 0.03f;
	float scoreW = scoreH * (118.0f / 15.f);

	// Rendering des sprites
	m_life = new Sprite(m_renderer, config.GetString("PLAYER_LIFE_SPRITE_PATH", "").c_str(), { lifeW, lifeH });
	m_life->m_srcRect = { 0.0f, 0.0f, 12.0f, 14.0f };

	m_healthBarBoss = new Sprite(m_renderer, config.GetString("BOSS_BAR_SPRITE_PATH", "").c_str(), { m_bossBarWidth, bossLifeH });
	m_healthBarBoss->m_srcRect = { 0.0f, 0.0f, 101.0f, 15.0f };

	m_healthFillBoss = new Sprite(m_renderer, config.GetString("BOSS_BAR_FILL_PATH", "").c_str(), { m_bossBarWidth, bossLifeH });
	m_healthFillBoss->m_srcRect = { 0.0f, 0.0f, 101.0f, 15.0f };

	m_score = new Sprite(m_renderer, config.GetString("PLAYER_SCORE_SPRITE_PATH", "").c_str(), { scoreW, scoreH });
	m_score->m_srcRect = { 0.0f,0.0f, 118.0f, 15.0f };

	m_popCat = new Sprite(m_renderer, config.GetString("PopCat", "").c_str(), { 144.0f, 144.0f });
	m_popCat->m_srcRect = { 0.0f,0.0f, 144.0f, 144.0f };
	m_popCatAnim.frameWidth = 144.0f;
	m_popCatAnim.frameHeight = 148.0f;
	m_popCatAnim.PlayAnimation(0, 2, 0.15f);

	return true;
}

void RenderingManager::Clear()
{
	SDL_SetRenderDrawColor(m_renderer, 30, 40, 60, 255);
	SDL_RenderClear(m_renderer);
}

void RenderingManager::Shutdown() // On arrete tout et detruit tout
{
	if (m_titleText) { TTF_DestroyText(m_titleText); m_titleText = nullptr; }
	if (m_startText) { TTF_DestroyText(m_startText); m_startText = nullptr; }
	if (m_gameOverText) { TTF_DestroyText(m_gameOverText); m_gameOverText = nullptr; }
	if (m_titleFont) { TTF_CloseFont(m_titleFont); m_titleFont = nullptr; }
	if (m_subtitleFont) { TTF_CloseFont(m_subtitleFont); m_subtitleFont = nullptr; }
	if (m_victoryText) { TTF_DestroyText(m_victoryText); m_victoryText = nullptr; }
	if (m_scoreText) { TTF_DestroyText(m_scoreText); m_scoreText = nullptr; }
	if (m_restartText) { TTF_DestroyText(m_restartText); m_restartText = nullptr; }
	if (m_quitText) { TTF_DestroyText(m_quitText); m_quitText = nullptr; }
	if (m_orText) { TTF_DestroyText(m_orText); m_orText = nullptr; }
	if (m_pauseTitleText) { TTF_DestroyText(m_pauseTitleText); m_pauseTitleText = nullptr; }
	if (m_optionsTitleText) { TTF_DestroyText(m_optionsTitleText); m_optionsTitleText = nullptr; }

	if (m_life) { delete m_life; m_life = nullptr; }
	if (m_healthBarBoss) { delete m_healthBarBoss; m_healthBarBoss = nullptr; }
	if (m_healthFillBoss) { delete m_healthFillBoss; m_healthFillBoss = nullptr; }
	if (m_score) { delete m_score; m_score = nullptr; }

	if (m_popCat) { delete m_popCat; m_popCat = nullptr; }

	for (TTF_Text* lines : m_creditsText) {
		TTF_DestroyText(lines);
	}

	m_creditsText.clear();

	for (TTF_Text* option : m_pauseOptionsText) {
		TTF_DestroyText(option);
	}

	m_pauseOptionsText.clear();

	for (TTF_Text* item : m_optionsItemsText) {
		TTF_DestroyText(item);
	}

	m_optionsItemsText.clear();

	if (m_textEngine) {
		TTF_DestroyRendererTextEngine(m_textEngine);
		m_textEngine = nullptr;
		TTF_Quit();
	}

	if (m_renderer) {
		m_parallax.DestroyParallax();
		SDL_DestroyRenderer(m_renderer);
		m_renderer = nullptr;
	}
	if (m_window) {
		SDL_DestroyWindow(m_window);
		m_window = nullptr;
	}
}

void RenderingManager::DrawBackground(float deltaTime) // Render de la Parallax
{
	m_parallax.RenderParallax(m_renderer, deltaTime, { m_width, m_height });
}

void RenderingManager::DrawCenteredText(TTF_Text* text, float posY)
{
	if (!text) { return; }

	int textW = 0;
	int textH = 0;
	TTF_GetTextSize(text, &textW, &textH);
	TTF_DrawRendererText(text, (m_width - textW) * 0.5f, posY - textH * 0.5f);
}

void RenderingManager::DrawStartScreen(float timeSeconds)
{
	DrawCenteredText(m_titleText, m_height * 0.35f);

	bool showStartText = static_cast<int>(timeSeconds * 2.0f) % 2 == 0;
	if (showStartText) {
		DrawCenteredText(m_startText, m_height * 0.55f);
	}
}

void RenderingManager::DrawPauseScreen(int selectedOption)
{
	SDL_SetRenderDrawBlendMode(m_renderer, SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 150);
	SDL_RenderFillRect(m_renderer, nullptr);

	DrawCenteredText(m_pauseTitleText, m_height * 0.28f);

	for (int i = 0; i < m_pauseOptionsText.size(); i++) {
		if (i == selectedOption) {
			TTF_SetTextColor(m_pauseOptionsText[i], 255, 220, 0, 255);
		}
		else {
			TTF_SetTextColor(m_pauseOptionsText[i], 255, 255, 255, 255);
		}

		float posY = m_height * 0.45f + i * (m_height * 0.08f);
		DrawCenteredText(m_pauseOptionsText[i], posY);
	}
}

void RenderingManager::DrawOptionsScreen(int selectedOption, float musicVolume, float sfxVolume)
{
	SDL_SetRenderDrawBlendMode(m_renderer, SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 150);
	SDL_RenderFillRect(m_renderer, nullptr);

	DrawCenteredText(m_optionsTitleText, m_height * 0.28f);

	int musicPercent = static_cast<int>(musicVolume * 100.0f + 0.5f);
	int sfxPercent = static_cast<int>(sfxVolume * 100.0f + 0.5f);

	std::string musicLabel = "MUSIQUE : < " + std::to_string(musicPercent) + "% >";
	std::string sfxLabel = "SFX : < " + std::to_string(sfxPercent) + "% >";

	if (m_optionsItemsText.size() >= 2) {
		TTF_SetTextString(m_optionsItemsText[0], musicLabel.c_str(), 0);
		TTF_SetTextString(m_optionsItemsText[1], sfxLabel.c_str(), 0);
	}

	for (int i = 0; i < m_optionsItemsText.size(); i++) {
		if (i == selectedOption) {
			TTF_SetTextColor(m_optionsItemsText[i], 255, 220, 0, 255);
		}
		else {
			TTF_SetTextColor(m_optionsItemsText[i], 255, 255, 255, 255);
		}

		float posY = m_height * 0.46f + i * (m_height * 0.09f);
		DrawCenteredText(m_optionsItemsText[i], posY);
	}
}

void RenderingManager::DrawGameOverScreen(float timeSeconds)
{
	DrawCenteredText(m_gameOverText, m_height * 0.40f);
}

void RenderingManager::DrawVictoryScreen(float timeSecond)
{
	DrawCenteredText(m_victoryText, m_height * 0.40f);
}

void RenderingManager::DrawPlayerHealth(int hp)
{
	for (int i = 0; i < hp; i++) {
		float posX = 20.0f + i * (m_life->m_dstRect.w + 10.0f);
		m_life->SetPosition({ posX, 20.0f });
		m_life->Draw(m_renderer);
	}
}

void RenderingManager::DrawBossHealth(int hp, int hpMax) {
	float posX = (m_width - m_bossBarWidth) * 0.5f;
	float posY = 20.f;

	float healthRatio = static_cast<float>(hp) / static_cast<float>(hpMax);

	float visibleFill = 22.0f + 74.0f * healthRatio;

	if (healthRatio < 0.0f) {
		healthRatio = 0.0f;
		visibleFill = 0;
	}

	m_healthFillBoss->m_srcRect.w = visibleFill;
	m_healthFillBoss->m_dstRect.w = m_bossBarWidth * (visibleFill / 101.0f);

	m_healthFillBoss->SetPosition({ posX, posY });
	m_healthBarBoss->SetPosition({ posX, posY });

	m_healthFillBoss->Draw(m_renderer);
	m_healthBarBoss->Draw(m_renderer);
}

void RenderingManager::DrawCreditsScreen(float timeSeconds, float deltaTime) {
	for (int i = 0; i < m_creditsText.size(); i++) {
		float y = m_height + (i * 70.0f) - (timeSeconds * 80.0f);

		DrawCenteredText(m_creditsText[i], y);
	}
	m_popCatAnim.UpdateAnimation(deltaTime, m_popCat->m_srcRect);

	float catX = (m_width - m_popCat->m_dstRect.w) * 0.5f;
	float catY = m_height + (m_creditsText.size() * 70.0f) - (timeSeconds * 80.0f);
	m_popCat->SetPosition({ catX, catY });
	m_popCat->Draw(m_renderer);

	if (catY + m_popCat->m_dstRect.h < 0.0f) {
		bool showRestartText = static_cast<int>(timeSeconds * 2.0f) % 2 == 0;
		if (showRestartText == true) {
			DrawCenteredText(m_restartText, m_height * 0.42f);
			DrawCenteredText(m_quitText, m_height * 0.58f);
		}
		DrawCenteredText(m_orText, m_height * 0.50f);
	}
}

void RenderingManager::DrawPlayerScore(int ennemyDead) {
	float posX = m_width - (m_score->m_dstRect.w + 20.0f);
	m_score->SetPosition({ posX, 20.0f });
	m_score->Draw(m_renderer);

	std::string scoreTextString = std::to_string(ennemyDead);
	TTF_SetTextString(m_scoreText, scoreTextString.c_str(), 0);

	int textW = 0;
	int textH = 0;

	TTF_GetTextSize(m_scoreText, &textW, &textH);

	float textX = posX + (m_score->m_dstRect.w - textW) * 0.5f;
	float textY = 20.0f + (m_score->m_dstRect.h - textH) * 0.5f;

	TTF_DrawRendererText(m_scoreText, textX, textY);
}