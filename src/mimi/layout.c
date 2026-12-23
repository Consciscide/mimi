#include <mimi.h>

SDL_FRect MimiComputeWidgetRectangle(MimiContext *context, const Vector2 *dimensions,
                                     const Vector2 *alignment, unsigned int shouldAdvanceCursor)
{
    if (dimensions == NULL || alignment == NULL) return (SDL_FRect){0.0f, 0.0f, 0.0f, 0.0f};

    SDL_FRect rectangle = {-(dimensions->x * alignment->x), +(dimensions->y * alignment->y),
                           dimensions->x, dimensions->y};

    rectangle.x += context->cursor.x;
    rectangle.y += context->cursor.y;
    if (shouldAdvanceCursor == 1) context->cursor.y += dimensions->y;

    return rectangle;
}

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
