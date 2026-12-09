#include "pch.h"
#include "main.h"

#include "RenderingManager.h"
#include "GameManager.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[])
{
    RenderingManager rm;
    GameManager gm;

    rm.CreateWindows();

    gm.Initialize(rm.GetWidth(), rm.GetHeight(), rm.GetRenderer(), rm);

    rm.DeleteRenderer();
    rm.DeleteWindows();

    SDL_Quit();
    return 0;
}
