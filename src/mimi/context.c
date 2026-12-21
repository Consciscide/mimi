#include "mimi.h"
#include <stdio.h>

MimiContext *mimiActiveContext = NULL;

Vector2 mimiFallbackPosition = {0.0f, 0.0f};
MimiTheme mimiFallbackTheme  = {
    .colorT = {0,   0,   0,   0  }, // Transparent
    .colorA = {0,   0,   0,   255}, // 0.0x
    .colorB = {51,  51,  51,  255}, // 0.2x
    .colorC = {102, 102, 102, 255}, // 0.4x
    .colorD = {153, 153, 153, 255}, // 0.6x
    .colorE = {204, 204, 204, 255}, // 0.8x
    .colorF = {255, 255, 255, 255}, // 1.0x
};

void MimiBegin(SDL_Renderer *renderer, Vector2 *cursor, TTF_Font *font, MimiTheme *theme)
{
    if (cursor == NULL) cursor = &mimiFallbackPosition;
    if (theme == NULL) theme = &mimiFallbackTheme;

    static MimiContext context = {0};

    context.renderer = renderer;

    context.hasNextPosition = 0;
    context.nextPosition    = (Vector2){0.0f, 0.0f};
    context.cursor          = *cursor;

    context.themeStackCount = 0;
    context.defaultTheme    = theme;
    context.currentTheme    = theme;

    context.fontStackCount = 0;
    context.defaultFont    = font;
    context.currentFont    = font;

    mimiActiveContext = &context;
}

void MimiEnd(void) { mimiActiveContext = NULL; }

void MimiSetCursorPosition(Vector2 *position)
{
    if (mimiActiveContext == NULL || position == NULL) return;
    mimiActiveContext->cursor = *position;
}

void MimiSetNextWidgetPosition(Vector2 *position)
{
    if (mimiActiveContext == NULL || position == NULL) return;
    mimiActiveContext->hasNextPosition = 1;
    mimiActiveContext->nextPosition    = *position;
}

void MimiFontBegin(TTF_Font *font)
{
    if (mimiActiveContext == NULL) return;

    if (mimiActiveContext->fontStackCount < MIMI_MAX_FONT_STACK)
    {
        mimiActiveContext->fontStack[mimiActiveContext->fontStackCount++] =
            mimiActiveContext->currentFont;
    }

    if (font != NULL) mimiActiveContext->currentFont = font;
}

void MimiFontEnd(void)
{
    if (mimiActiveContext == NULL) return;

    if (mimiActiveContext->fontStackCount > 0)
        mimiActiveContext->currentFont =
            mimiActiveContext->fontStack[--mimiActiveContext->fontStackCount];
    else
        mimiActiveContext->currentFont = mimiActiveContext->defaultFont;
}

void MimiThemeBegin(MimiTheme *theme)
{
    if (mimiActiveContext == NULL) return;

    if (mimiActiveContext->themeStackCount < MIMI_MAX_THEME_STACK)
    {
        mimiActiveContext->themeStack[mimiActiveContext->themeStackCount++] =
            mimiActiveContext->currentTheme;
    }

    if (theme != NULL) mimiActiveContext->currentTheme = theme;
}

void MimiThemeEnd(void)
{
    if (mimiActiveContext == NULL) return;

    if (mimiActiveContext->themeStackCount > 0)
        mimiActiveContext->currentTheme =
            mimiActiveContext->themeStack[--mimiActiveContext->themeStackCount];
    else
        mimiActiveContext->currentTheme = mimiActiveContext->defaultTheme;
}

void MimiClean(void) { MimiFreeTextCache(&mimiTextCache); }
