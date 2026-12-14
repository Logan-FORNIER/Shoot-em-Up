#include "RenderingManager.h"

RenderingManager::~RenderingManager()
{
	Shutdown();
}

bool RenderingManager::Init(const Config& config)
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


	m_parallax.AddLayers(m_renderer, config.GetString("PARALLAX_LAYER_1_PATH", "").c_str(),
		0.2f);

	m_parallax.AddLayers(m_renderer, config.GetString("PARALLAX_LAYER_2_PATH", "").c_str(),
		0.4f);

	m_parallax.AddLayers(m_renderer, config.GetString("PARALLAX_LAYER_3_PATH", "").c_str(),
		0.7f);

	m_parallax.AddLayers(m_renderer, config.GetString("PARALLAX_LAYER_4_PATH", "").c_str(),
		1.0f);

	return true;
}

void RenderingManager::Clear()
{
	SDL_SetRenderDrawColor(m_renderer, 30, 40, 60, 255);
	SDL_RenderClear(m_renderer);
}

void RenderingManager::Shutdown()
{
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
