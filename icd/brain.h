#ifndef HEADER_BRAIN
#define HEADER_BRAIN

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

typedef struct
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;

    int isRunning;
    float deltaTime;
    int windowWidth, windowHeight;

} Brain;

int BrainBoot(Brain *brain, const char *initialWindowTitle, int initialWindowWidth,
              int initialWindowHeight);
void BrainRun(Brain *brain);
void BrainExit(Brain *brain);

void BrainSetup(Brain *brain);
void BrainUpdate(Brain *brain);
void BrainRender(Brain *brain);
void BrainClean(Brain *brain);

void BrainPollEvent(Brain *brain);

#endif
