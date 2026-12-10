#include "RenderingManager.h"

RenderingManager::~RenderingManager()
{
	Shutdown();
}

bool RenderingManager::Init(const char* title)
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

	if (!SDL_CreateWindowAndRenderer(title, mode->w, mode->h, 0, &m_window, &m_renderer)) {
		SDL_Log("Creation fenetre/renderer impossible : %s", SDL_GetError());
		SDL_Quit();
		return false;
	}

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
		SDL_DestroyRenderer(m_renderer);
		m_renderer = nullptr;
	}
	if (m_window) {
		SDL_DestroyWindow(m_window);
		m_window = nullptr;
	}
}
