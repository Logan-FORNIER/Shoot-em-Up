#include "RenderingManager.h"
#include "GameManager.h"
#include "Config.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[])
{
	Config config;
	if (!config.Load("../../config/config.txt")) {
		SDL_Log("Config non chargee, utilisation des valeurs par defaut.");
	}

	RenderingManager rm;
	if (!rm.Init("Shootem Up")) {
		return 1;
	}

	{
		GameManager gm;
		gm.Initialize(rm, config);
		gm.Run(rm, config);
	}

	rm.Shutdown();
	SDL_Quit();
	return 0;
}
