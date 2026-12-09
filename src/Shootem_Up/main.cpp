#include "main.h"

#include "RenderingManager.h"
#include "GameManager.h"
#include "Config.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[])
{
    RenderingManager rm;
    GameManager gm;
    Config config;

    if (!config.Load("../../config/config.txt")) {
        SDL_Log("Config non chargee, utilisation des valeurs par defaut.");
    }

    rm.CreateWindows();

    gm.Initialize(rm.GetWidth(), rm.GetHeight(), rm.GetRenderer(), rm, config);

    rm.DeleteRenderer();
    rm.DeleteWindows();

    SDL_Quit();
    return 0;
}
