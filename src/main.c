#include "ast.h"
#include "brain.h"
#include "mimi.h"
#include <stdio.h>

Brain brain;

int main(void)
{
    if (BrainBoot(&brain, "Example", 1280, 720) == 1) return 1;
    BrainRun(&brain);
    BrainExit(&brain);
    return 0;
}

void BrainSetup(Brain *brain) { AssetSetup(); }

void BrainClean(Brain *brain)
{
    AssetClean();
    MimiClean();
}

void BrainUpdate(Brain *brain) {}

void BrainRender(Brain *brain)
{
    Vector2 windowCenter = {brain->windowWidth * 0.5f, brain->windowHeight * 0.5f};

    // Comvined dimensions of all widgets
    Vector2 combinedDimensions = {0.0f, (mimiDimensionDC.y * 3.0f) + (mimiDimensionAB.y * 1.0f)};

    MimiBegin(
        brain->renderer,
        &(Vector2){windowCenter.x + combinedDimensions.x, windowCenter.y - combinedDimensions.y},
        defaultFont, NULL);
    {
        MimiText("Example Program", NULL, NULL, NULL);
        MimiText("(Press arrow keys to navigate)", NULL, NULL, NULL);
        MimiSpacing(NULL);

        // Set cursor's x axis to the window's center offset to the left
        mimiActiveContext->cursor.x = windowCenter.x - mimiDimensionBA.x * 0.125f;

        if (MimiButton("printf(\"\\nHello World!\");", &mimiDimensionEC, &mimiAlignmentAC, NULL))
            printf("\nHello World!");

        // Set cursor's x axis to the window's center offset to the right
        mimiActiveContext->cursor.x = windowCenter.x + mimiDimensionBA.x * 0.125f;

        // Offset cursor's y axis by one widget height
        mimiActiveContext->cursor.y -= mimiDimensionEC.y;

        if (MimiButton("Exit Program", &mimiDimensionEC, &mimiAlignmentBC, NULL))
            brain->isRunning = 0;
    }
    MimiEnd();
}

void BrainPollEvent(Brain *brain)
{
    switch (brain->event.type)
    {
    case SDL_EVENT_KEY_DOWN:
        switch (brain->event.key.key)
        {
        case SDLK_LEFT:
            MimiNavigate(MIMI_DIRECTION_LEFT);
            break;
        case SDLK_DOWN:
            MimiNavigate(MIMI_DIRECTION_DOWN);
            break;
        case SDLK_UP:
            MimiNavigate(MIMI_DIRECTION_UP);
            break;
        case SDLK_RIGHT:
            MimiNavigate(MIMI_DIRECTION_RIGHT);
            break;
        case SDLK_SPACE:
            MimiProcessEvent(MIMI_EVENT_PRESS);
            break;
        }
        break;
    case SDL_EVENT_KEY_UP:
        switch (brain->event.key.key)
        {
        case SDLK_SPACE:
            MimiProcessEvent(MIMI_EVENT_LIFT);
            break;
        }
        break;
    }
}
