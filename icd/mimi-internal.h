#ifndef HEADER_MIMI_INTERNAL
#define HEADER_MIMI_INTERNAL

#include "mimi.h"

// Event
void MimiRegisterFocusableWidget(unsigned int id, SDL_FRect *rectangle);

// Layout
SDL_FRect MimiComputeWidgetRectangle(MimiContext *context, const Vector2 *dimensions,
                                     const Vector2 *alignment);

// Rendering
void MimiRenderText(SDL_Renderer *renderer, MimiTextCache *cache, TTF_Font *font, const char *text,
                    SDL_Color color, SDL_FRect *rectangle, const Vector2 *alignment);

#endif
