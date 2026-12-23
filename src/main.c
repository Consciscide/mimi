#include "ast.h"
#include "brain.h"
#include "mimi-preset.h"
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
    Vector2 windowCenter          = {brain->windowWidth * 0.5f, brain->windowHeight * 0.5f};
    Vector2 cursorInitialPosition = {windowCenter.x, windowCenter.y - 128.0f};

    MimiRefreshActiveWidgets();

    MimiBegin(brain->renderer, &cursorInitialPosition, defaultFont, NULL);
    {
        MimiText("Example Program", NULL, NULL, NULL);
        MimiText("(Press arrow keys to navigate)", NULL, NULL, NULL);
        MimiSpacing(NULL);
        MimiSpacing(NULL);

        static unsigned int submenu = 0;
        MimiCheckbox("I'm a checkbox!", &submenu, NULL, NULL, NULL, NULL);

        mimiActiveContext->cursor.y -= mimiFallbackWidgetDimensions.y;
        mimiActiveContext->cursor.x +=
            (mimiFallbackWidgetDimensions.x * 0.5f) + mimiFallbackSpacingDimensions.x;

        MimiText("<- Opens Submenu", NULL, &mimiAlignmentBC, &mimiAlignmentBC);

        mimiActiveContext->cursor.x = cursorInitialPosition.x;

        MimiSpacing(NULL);

        if (submenu == 1)
        {
            if (MimiButton("I'm a button!", NULL, NULL, NULL)) printf("Hello World!\n");

            mimiActiveContext->cursor.y -= mimiFallbackWidgetDimensions.y;
            mimiActiveContext->cursor.x +=
                (mimiFallbackWidgetDimensions.x * 0.5f) + mimiFallbackSpacingDimensions.x;

            MimiText("<- Prints \"Hello World!\"", NULL, &mimiAlignmentBC, &mimiAlignmentBC);

            mimiActiveContext->cursor.x = cursorInitialPosition.x;
            MimiSpacing(NULL);
            MimiSpacing(NULL);
        }

        if (MimiButton("I'm a button!", NULL, NULL, NULL)) brain->isRunning = 0;

        mimiActiveContext->cursor.y -= mimiFallbackWidgetDimensions.y;
        mimiActiveContext->cursor.x +=
            (mimiFallbackWidgetDimensions.x * 0.5f) + mimiFallbackSpacingDimensions.x;

        MimiText("<- Exits Program", NULL, &mimiAlignmentBC, &mimiAlignmentBC);

        mimiActiveContext->cursor.x = cursorInitialPosition.x;
        MimiSpacing(NULL);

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
