#include <mimi-internal.h>

SDL_FRect MimiComputeWidgetRectangle(MimiContext *context, const Vector2 *dimensions,
                                     const Vector2 *alignment)
{
    if (dimensions == NULL || alignment == NULL) return (SDL_FRect){0.0f, 0.0f, 0.0f, 0.0f};

    SDL_FRect rectangle = {-(dimensions->x * alignment->x), +(dimensions->y * alignment->y),
                           dimensions->x, dimensions->y};

    if (context->hasNextPosition == 1)
    {
        rectangle.x += context->nextPosition.x;
        rectangle.y += context->nextPosition.y;
        context->hasNextPosition = 0;
    }
    else
    {
        rectangle.x += context->cursor.x;
        rectangle.y += context->cursor.y;
        context->cursor.y += dimensions->y;
    }

    return rectangle;
}
