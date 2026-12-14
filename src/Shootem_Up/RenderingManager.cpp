#include "RenderingManager.h"

RenderingManager::~RenderingManager()
{
	Shutdown();
}

bool RenderingManager::Init()
{
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_Log("Initialisation SDL impossible : %s", SDL_GetError());
		return false;
	}

	SDL_DisplayID display = SDL_GetPrimaryDisplay();
	const SDL_DisplayMode* mode = SDL_GetDesktopDisplayMode(display);
	if (!mode) {
		SDL_Log("Mode d'affichage introuvable : %s", SDL_GetError());
		SDL_Quit();
		return false;
	}

	m_width = static_cast<float>(mode->w);
	m_height = static_cast<float>(mode->h);

	if (!SDL_CreateWindowAndRenderer("ShootEm Up", mode->w, mode->h, 0, &m_window, &m_renderer)) {
		SDL_Log("Creation fenetre/renderer impossible : %s", SDL_GetError());
		SDL_Quit();
		return false;
	}


	m_parallax.AddLayers(m_renderer,
		"../../res/Shootem_Up/2D Space Parallax Backgrounds/Purple/T_PurpleBackground_Version2_Layer1.png",
		0.2f);

	m_parallax.AddLayers(m_renderer,
		"../../res/Shootem_Up/2D Space Parallax Backgrounds/Purple/T_PurpleBackground_Version2_Layer2.png",
		0.4f);

	m_parallax.AddLayers(m_renderer,
		"../../res/Shootem_Up/2D Space Parallax Backgrounds/Purple/T_PurpleBackground_Version2_Layer3.png",
		0.7f);

	m_parallax.AddLayers(m_renderer,
		"../../res/Shootem_Up/2D Space Parallax Backgrounds/Purple/T_PurpleBackground_Version2_Layer4.png",
		1.0f);

	TTF_Init();
	m_textEngine = TTF_CreateRendererTextEngine(m_renderer);
	m_titleFont = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 72.0f);
	m_subtitleFont = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 36.0f);

	m_titleText = TTF_CreateText(m_textEngine, m_titleFont, "SHOOT'EM UP", 0);
	TTF_SetTextColor(m_titleText, 255, 255, 255, 255);

	m_startText = TTF_CreateText(m_textEngine, m_subtitleFont, "PRESS SPACE TO START", 0);
	TTF_SetTextColor(m_startText, 255, 0, 0, 255);

	return true;
}

void RenderingManager::Clear()
{
	SDL_SetRenderDrawColor(m_renderer, 30, 40, 60, 255);
	SDL_RenderClear(m_renderer);
}

void RenderingManager::Shutdown()
{
	if (m_titleText) {
		TTF_DestroyText(m_titleText);
		m_titleText = nullptr;
	}
	if (m_startText) {
		TTF_DestroyText(m_startText);
		m_startText = nullptr;
	}
	if (m_titleFont) {
		TTF_CloseFont(m_titleFont);
		m_titleFont = nullptr;
	}
	if (m_subtitleFont) {
		TTF_CloseFont(m_subtitleFont);
		m_subtitleFont = nullptr;
	}
	if (m_textEngine) {
		TTF_DestroyRendererTextEngine(m_textEngine);
		m_textEngine = nullptr;
	}
	TTF_Quit();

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

void RenderingManager::DrawBackground(float deltaTime)
{
	m_parallax.RenderParallax(m_renderer, deltaTime, { m_width, m_height });
}

void RenderingManager::DrawStartScreen(float timeSeconds)
{
	if (m_titleText) {
		int titleW = 0;
		int titleH = 0;
		TTF_GetTextSize(m_titleText, &titleW, &titleH);
		TTF_DrawRendererText(m_titleText, (m_width - titleW) * 0.5f, m_height * 0.35f - titleH * 0.5f);
	}

	if (m_startText && std::fmod(timeSeconds, 1.0f) < 0.65f) {
		int startW = 0;
		int startH = 0;
		TTF_GetTextSize(m_startText, &startW, &startH);
		TTF_DrawRendererText(m_startText, (m_width - startW) * 0.5f, m_height * 0.55f - startH * 0.5f);
	}
}
