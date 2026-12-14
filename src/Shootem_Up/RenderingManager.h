#pragma once
#include "Parallax.h"
#include "Config.h"

class RenderingManager {
private:
	SDL_Window* m_window = nullptr;
	SDL_Renderer* m_renderer = nullptr;
	float m_width = 0.0f;
	float m_height = 0.0f;

	Parallax m_parallax;

public:
	RenderingManager() {}
	~RenderingManager();

	bool Init(const Config& config);
	void Clear();
	void DrawBackground(float deltaTime);
	void Present() { SDL_RenderPresent(m_renderer); }
	void Shutdown();

	SDL_Renderer* GetRenderer() const { return m_renderer; }
	SDL_Window* GetWindow() const { return m_window; }
	float GetWidth() const { return m_width; }
	float GetHeight() const { return m_height; }
};
