#include "mimi-internal.h"
#include <stdio.h>

MimiTextCache mimiTextCache = {0};

void MimiRenderText(SDL_Renderer *renderer, MimiTextCache *cache, TTF_Font *font, const char *text,
                    SDL_Color color, SDL_FRect *rectangle, const Vector2 *alignment)
{
    if (renderer == NULL || cache == NULL || font == NULL || text == NULL || alignment == NULL)
        return;

    Vector2 textDimensions   = {0.0f, 0.0f};
    SDL_Texture *textTexture = MimiGetCachedText(renderer, cache, font, text, &textDimensions);

    if (textTexture == NULL) return;

    SDL_FRect textRectangle = {rectangle->x + (rectangle->w - textDimensions.x) * alignment->x,
                               rectangle->y + (rectangle->h - textDimensions.y) * alignment->y,
                               textDimensions.x, textDimensions.y};
    SDL_SetTextureColorMod(textTexture, color.r, color.g, color.b);
    SDL_RenderTexture(renderer, textTexture, NULL, &textRectangle);
}

SDL_Texture *MimiGetCachedText(SDL_Renderer *renderer, MimiTextCache *cache, TTF_Font *font,
                               const char *text, Vector2 *outDimensions)
{
    if (renderer == NULL || cache == NULL || font == NULL || text == NULL) return NULL;

    // Search for a matching item in cache
    for (int i = 0; i < cache->count; i++)
    {
        MimiCachedText *item = &cache->items[i];
        if ((item->font == font) && (strcmp(item->text, text) == 0))
        {
            outDimensions->x = (float)item->w;
            outDimensions->y = (float)item->h;

            return item->texture;
        }
    }

    if (cache->count > MAX_CACHED_TEXTS) return NULL;

    // Generate the text's texture then cache it
    SDL_Surface *surface = TTF_RenderText_Blended(font, text, 0, (SDL_Color){255, 255, 255, 255});
    if (surface == NULL) return NULL;

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    outDimensions->x     = surface->w;
    outDimensions->y     = surface->h;
    SDL_DestroySurface(surface);

    MimiCachedText *newItem = &cache->items[cache->count++];
    snprintf(newItem->text, MAX_TEXT_LENGTH, "%s", text);
    newItem->font    = font;
    newItem->texture = texture;
    newItem->w       = outDimensions->x;
    newItem->h       = outDimensions->y;

    return texture;
}

void MimiFreeTextCache(MimiTextCache *cache)
{
    if (cache == NULL) return;
    for (int i = 0; i < cache->count; i++) SDL_DestroyTexture(cache->items[i].texture);
    cache->count = 0;
}
