#include "brain.h"

int BrainBoot(Brain *brain, const char *InitialWindowTitle, int initialWindowWidth,
              int initialWindowHeight)
{
    SDL_Log("Booting Brain...");

    if (SDL_Init(SDL_INIT_VIDEO) == 0)
    {
        SDL_Log("[ERROR] Failed to initialize SDL: %s", SDL_GetError());
        return 1;
    }

    if (TTF_Init() == 0)
    {
        SDL_Log("[ERROR] Failed to initialize SDL_ttf");
        return 1;
    }

    brain->window = SDL_CreateWindow(InitialWindowTitle, initialWindowWidth, initialWindowHeight,
                                     SDL_WINDOW_RESIZABLE);
    if (brain->window == 0)
    {
        SDL_Log("[ERROR] Failed to create window: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    brain->renderer = SDL_CreateRenderer(brain->window, NULL);
    if (brain->renderer == 0)
    {
        SDL_Log("[ERROR] Failed to create renderer: %s", SDL_GetError());
        SDL_DestroyWindow(brain->window);
        SDL_Quit();
        return 1;
    }

    brain->isRunning = 1;
    SDL_Log("Brain booted successfully!");

    BrainSetup(brain);

    return 0;
}

void BrainRun(Brain *brain)
{
    while (brain->isRunning == 1)
    {
        while (SDL_PollEvent(&brain->event) == 1)
        {
            if (brain->event.type == SDL_EVENT_QUIT) brain->isRunning = 0;
            BrainPollEvent(brain);
        }

        SDL_GetWindowSizeInPixels(brain->window, &brain->windowWidth, &brain->windowHeight);

        BrainUpdate(brain);

        SDL_SetRenderDrawColor(brain->renderer, 0, 0, 0, 255);
        SDL_RenderClear(brain->renderer);

        BrainRender(brain);

        SDL_RenderPresent(brain->renderer);
    }
}

void BrainExit(Brain *brain)
{
    SDL_Log("Exiting Brain...");

    if (brain->renderer != NULL) { SDL_DestroyRenderer(brain->renderer); }

    if (brain->window != NULL) { SDL_DestroyWindow(brain->window); }

    BrainClean(brain);

    SDL_Quit();
    TTF_Quit();
    SDL_Log("Brain Exited successfully!");
}
