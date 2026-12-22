#include "mimi-internal.h"
#include <float.h>

Vector2 mimiFocusableWidgets[MIMI_MAX_WIDGET_STACK]   = {0};
unsigned int mimiActiveWidgets[MIMI_MAX_WIDGET_STACK] = {0};

int mimiPressedWidget   = -1;
int mimiFocusedWidget   = -1;
int mimiTriggeredWidget = -1;

void MimiRefreshActiveWidgets()
{
    for (int i = 0; i < MIMI_MAX_WIDGET_STACK; i++) mimiActiveWidgets[i] = 0;
}

void MimiRegisterFocusableWidget(unsigned int id, SDL_FRect *rectangle)
{
    if (rectangle == NULL || id >= MIMI_MAX_WIDGET_STACK) return;

    mimiFocusableWidgets[id] =
        (Vector2){rectangle->x + rectangle->w * 0.5f, rectangle->y + rectangle->h * 0.5f};
    mimiActiveWidgets[id] = 1;

    if (mimiFocusedWidget == -1) mimiFocusedWidget = id;
}

void MimiNavigate(MimiDirection direction)
{
    if (mimiFocusedWidget == -1 || mimiFocusedWidget >= MIMI_MAX_WIDGET_STACK) return;

    Vector2 *focusedPosition = &mimiFocusableWidgets[mimiFocusedWidget];

    float bestScore = -FLT_MAX;
    int bestWidget  = -1;

    for (int i = 0; i < MIMI_MAX_WIDGET_STACK; i++)
    {
        if (i == mimiFocusedWidget || mimiActiveWidgets[i] == 0) continue;

        Vector2 *position = &mimiFocusableWidgets[i];

        float dx    = position->x - focusedPosition->x;
        float dy    = position->y - focusedPosition->y;
        float absDx = SDL_fabsf(dx);
        float absDy = SDL_fabsf(dy);
        float score = -FLT_MAX;

        switch ((int)direction)
        {
        case MIMI_DIRECTION_LEFT:
            if (dx < 0.0f && absDx >= absDy) score = +dx - absDy;
            break;
        case MIMI_DIRECTION_DOWN:
            if (dy > 0.0f && absDy >= absDx) score = -dy - absDx;
            break;
        case MIMI_DIRECTION_UP:
            if (dy < 0.0f && absDy >= absDx) score = +dy - absDx;
            break;
        case MIMI_DIRECTION_RIGHT:
            if (dx > 0.0f && absDx >= absDy) score = -dx - absDy;
            break;
        }

        if (score > bestScore)
        {
            bestScore  = score;
            bestWidget = i;
        }
    }

    if (bestWidget != -1) mimiFocusedWidget = bestWidget;
}

void MimiProcessEvent(MimiEvent event)
{
    if (mimiFocusedWidget == -1 || mimiFocusedWidget >= MIMI_MAX_WIDGET_STACK) return;

    switch ((int)event)
    {
    case MIMI_EVENT_PRESS:
        mimiPressedWidget = mimiFocusedWidget;
        break;
    case MIMI_EVENT_LIFT:
        mimiTriggeredWidget = mimiPressedWidget;
        mimiPressedWidget   = -1;
        break;
    }
}
