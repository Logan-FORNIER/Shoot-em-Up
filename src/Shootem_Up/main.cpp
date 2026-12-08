#include "pch.h"
#include "main.h"

#include "RenderingManager.h"
#include "InputManager.h"
#include "GameManager.h"
#include "Circle.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#define FRAME_TARGET_MS 16
#define SPEED 300

int main(int argc, char* argv[])
{
    RenderingManager rm;
    GameManager gm;

    rm.CreateWindows();

    bool running = true;

    float deltaTime = FRAME_TARGET_MS / 1000.0f;

    while (running) {
        float start = static_cast<int>(SDL_GetTicks());

        gm.Initialize(rm.GetWidth(), rm.GetHeight(), rm.GetRenderer());

        float elapsed = SDL_GetTicks() - start;
        float remain = FRAME_TARGET_MS - elapsed;

        if (elapsed < FRAME_TARGET_MS) {
            SDL_Delay(remain);
            deltaTime = FRAME_TARGET_MS / 1000.0f;
        }
        else {
            deltaTime = elapsed / 1000.0f;
        }
    }

    rm.DeleteRenderer();
    rm.DeleteWindows();

    SDL_Quit();
    return 0;
}
