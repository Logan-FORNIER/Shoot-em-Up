#include "pch.h"
#include "main.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#define FRAME_TARGET_MS 16

int main(int argc, char* argv[])
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation impossible : %s", SDL_GetError());
        return 1;
    }

    SDL_DisplayID display = SDL_GetPrimaryDisplay();
    const SDL_DisplayMode* mode = SDL_GetDesktopDisplayMode(display);

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    if (!SDL_CreateWindowAndRenderer(
        "Test SDL3", mode->w, mode->h, 0, &window, &renderer)) {
        SDL_Log("Creation impossible : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    bool running = true;

    while (running) {
        float start = static_cast<int>(SDL_GetTicks());

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }

            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_ESCAPE) {
                    running = false;
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 30, 40, 60, 255);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);

        float elapsed = SDL_GetTicks() - start;
        float remain = FRAME_TARGET_MS - elapsed;

        if (elapsed < FRAME_TARGET_MS) {
            SDL_Delay(remain);
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
