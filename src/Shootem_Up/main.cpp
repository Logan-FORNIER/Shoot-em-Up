#include "RenderingManager.h"
#include "GameManager.h"
#include "Config.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[])
{
	// Charge la Config
	Config config;
	if (!config.Load("../../config/config.txt")) {
		SDL_Log("Config non chargee, utilisation des valeurs par defaut.");
	}

	// Création de la fenetre SDL
	RenderingManager rm;
	rm.Init(config);

	// Lance le jeu
	GameManager gm;
	gm.Initialize(rm, config);
	gm.Run(rm, config);

	// Fermeture du jeu
	rm.Shutdown();
	SDL_Quit();
	return 0;
}
