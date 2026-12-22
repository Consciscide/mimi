#include "mimi-internal.h"

unsigned int MimiButtonInternal(unsigned int id, const char *lable, const Vector2 *dimensions,
                                const Vector2 *alignment, const Vector2 *textAlignment)
{
    if (mimiActiveContext == NULL || lable == NULL) return 0;
    if (dimensions == NULL) dimensions = &mimiDimensionDC;
    if (alignment == NULL) alignment = &mimiAlignmentCC;
    if (textAlignment == NULL) textAlignment = &mimiAlignmentCC;

    SDL_FRect rectangle = MimiComputeWidgetRectangle(mimiActiveContext, dimensions, alignment);

    MimiRegisterFocusableWidget(id, &rectangle);

    unsigned int pressed = (mimiPressedWidget == (int)id);

    SDL_Color rectangleColor = mimiActiveContext->currentTheme->colorA;
    SDL_Color outlineColor   = mimiActiveContext->currentTheme->colorC;
    SDL_Color textColor      = mimiActiveContext->currentTheme->colorC;

    if (pressed == 1)
    {
        rectangleColor = mimiActiveContext->currentTheme->colorC;
        outlineColor   = mimiActiveContext->currentTheme->colorE;
        textColor      = mimiActiveContext->currentTheme->colorE;
    }
    else if (mimiFocusedWidget == (int)id)
    {
        rectangleColor = mimiActiveContext->currentTheme->colorB;
        outlineColor   = mimiActiveContext->currentTheme->colorD;
        textColor      = mimiActiveContext->currentTheme->colorD;
    }

    // Draw Rectangle
    SDL_SetRenderDrawColor(mimiActiveContext->renderer, rectangleColor.r, rectangleColor.g,
                           rectangleColor.b, rectangleColor.a);
    SDL_RenderFillRect(mimiActiveContext->renderer, &rectangle);

    // Draw Outline
    SDL_SetRenderDrawColor(mimiActiveContext->renderer, outlineColor.r, outlineColor.g,
                           outlineColor.b, outlineColor.a);
    SDL_RenderRect(mimiActiveContext->renderer, &rectangle);

    // Draw Text
    MimiRenderText(mimiActiveContext->renderer, &mimiTextCache, mimiActiveContext->currentFont,
                   lable, textColor, &rectangle, textAlignment);

    if (mimiTriggeredWidget == (int)id)
    {
        mimiTriggeredWidget = -1;
        return 1;
    }

    return 0;
}

void MimiTextInternal(unsigned int id, const char *lable, const Vector2 *dimensions,
                      const Vector2 *alignment, const Vector2 *textAlignment)
{
    if (mimiActiveContext == NULL || lable == NULL) return;
    if (dimensions == NULL) dimensions = &mimiDimensionDC;
    if (alignment == NULL) alignment = &mimiAlignmentCC;
    if (textAlignment == NULL) textAlignment = &mimiAlignmentCC;

    SDL_FRect rectangle = MimiComputeWidgetRectangle(mimiActiveContext, dimensions, alignment);

    MimiRenderText(mimiActiveContext->renderer, &mimiTextCache, mimiActiveContext->currentFont,
                   lable, mimiActiveContext->currentTheme->colorC, &rectangle, textAlignment);
}

void MimiSpacingInternal(unsigned int id, const Vector2 *dimensions)
{
    if (mimiActiveContext == NULL) return;
    if (dimensions == NULL) dimensions = &mimiDimensionAB;

    if (mimiActiveContext->hasNextPosition == 1)
    {
        mimiActiveContext->cursor          = mimiActiveContext->nextPosition;
        mimiActiveContext->hasNextPosition = 0;
    }

    mimiActiveContext->cursor.y += dimensions->y;
}
