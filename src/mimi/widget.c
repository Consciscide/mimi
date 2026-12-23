#include "mimi.h"

Vector2 mimiFallbackDimensions        = {0.0f, 0.0f};
Vector2 mimiFallbackWidgetDimensions  = {192.0f, 24.0f};
Vector2 mimiFallbackBoxDimensions     = {24.0f, 24.0f};
Vector2 mimiFallbackSpacingDimensions = {16.0f, 16.0f};

Vector2 mimiFallbackAlignment = {0.5f, 0.5f};

unsigned int MimiButtonInternal(unsigned int id, const char *lable, const Vector2 *dimensions,
                                const Vector2 *alignment, const Vector2 *textAlignment)
{
    if (mimiActiveContext == NULL || lable == NULL) return 0;
    if (dimensions == NULL) dimensions = &mimiFallbackWidgetDimensions;
    if (alignment == NULL) alignment = &mimiFallbackAlignment;
    if (textAlignment == NULL) textAlignment = &mimiFallbackAlignment;

    SDL_FRect rectangle = MimiComputeWidgetRectangle(mimiActiveContext, dimensions, alignment, 1);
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

    // Render Rectangle
    SDL_SetRenderDrawColor(mimiActiveContext->renderer, rectangleColor.r, rectangleColor.g,
                           rectangleColor.b, rectangleColor.a);
    SDL_RenderFillRect(mimiActiveContext->renderer, &rectangle);

    // Render Outline
    SDL_SetRenderDrawColor(mimiActiveContext->renderer, outlineColor.r, outlineColor.g,
                           outlineColor.b, outlineColor.a);
    SDL_RenderRect(mimiActiveContext->renderer, &rectangle);

    // Render Text
    MimiRenderText(mimiActiveContext->renderer, &mimiTextCache, mimiActiveContext->currentFont,
                   lable, textColor, &rectangle, textAlignment);

    if (mimiTriggeredWidget == (int)id)
    {
        mimiTriggeredWidget = -1;
        return 1;
    }

    return 0;
}

unsigned int MimiCheckboxInternal(unsigned int id, const char *lable, unsigned int *value,
                                  const Vector2 *dimensions, const Vector2 *alignment,
                                  const Vector2 *boxDimensions, const Vector2 *textAlignment)
{
    if (mimiActiveContext == NULL || lable == NULL) return 0;
    if (dimensions == NULL) dimensions = &mimiFallbackWidgetDimensions;
    if (alignment == NULL) alignment = &mimiFallbackAlignment;
    if (boxDimensions == NULL) boxDimensions = &mimiFallbackBoxDimensions;
    if (textAlignment == NULL) textAlignment = &mimiFallbackAlignment;

    SDL_FRect rectangle = MimiComputeWidgetRectangle(mimiActiveContext, dimensions, alignment, 0);

    MimiRegisterFocusableWidget(id, &rectangle);

    SDL_FRect boxRectangle =
        MimiComputeWidgetRectangle(mimiActiveContext, boxDimensions, &(Vector2){0.0f, 0.5f}, 1);
    boxRectangle.x -= rectangle.w * 0.5f;

    SDL_FRect checkRectangle = {boxRectangle.x + 3.0f, boxRectangle.y + 3.0f,
                                boxRectangle.w - 6.0f, boxRectangle.h - 6.0f};

    unsigned int pressed = (mimiPressedWidget == (int)id);
    unsigned int checked = (*value == 1);

    SDL_Color boxRectangleColor   = mimiActiveContext->currentTheme->colorA;
    SDL_Color checkRectangleColor = mimiActiveContext->currentTheme->colorC;
    SDL_Color outlineColor        = mimiActiveContext->currentTheme->colorC;
    SDL_Color textColor           = mimiActiveContext->currentTheme->colorC;

    if (pressed == 1)
    {
        boxRectangleColor   = mimiActiveContext->currentTheme->colorC;
        checkRectangleColor = mimiActiveContext->currentTheme->colorE;
        outlineColor        = mimiActiveContext->currentTheme->colorE;
        textColor           = mimiActiveContext->currentTheme->colorE;
    }
    else if (mimiFocusedWidget == (int)id)
    {
        boxRectangleColor   = mimiActiveContext->currentTheme->colorB;
        checkRectangleColor = mimiActiveContext->currentTheme->colorD;
        outlineColor        = mimiActiveContext->currentTheme->colorD;
        textColor           = mimiActiveContext->currentTheme->colorD;
    }

    // Render Box Rectangle
    SDL_SetRenderDrawColor(mimiActiveContext->renderer, boxRectangleColor.r, boxRectangleColor.g,
                           boxRectangleColor.b, boxRectangleColor.a);
    SDL_RenderFillRect(mimiActiveContext->renderer, &boxRectangle);

    // Render Check Rectangle
    if (checked == 1)
    {
        SDL_SetRenderDrawColor(mimiActiveContext->renderer, checkRectangleColor.r,
                               checkRectangleColor.g, checkRectangleColor.b,
                               checkRectangleColor.a);
        SDL_RenderFillRect(mimiActiveContext->renderer, &checkRectangle);
    }

    // Render Outline
    SDL_SetRenderDrawColor(mimiActiveContext->renderer, outlineColor.r, outlineColor.g,
                           outlineColor.b, outlineColor.a);
    SDL_RenderRect(mimiActiveContext->renderer, &boxRectangle);

    // Render Text
    MimiRenderText(mimiActiveContext->renderer, &mimiTextCache, mimiActiveContext->currentFont,
                   lable, textColor,
                   &(SDL_FRect){boxRectangle.x + boxRectangle.w + mimiFallbackSpacingDimensions.x,
                                boxRectangle.y, mimiFallbackDimensions.x, boxRectangle.h},
                   &(Vector2){0.0f, 0.5f});

    if (mimiTriggeredWidget == (int)id)
    {
        *value              = !*value;
        mimiTriggeredWidget = -1;
        return 1;
    }

    return 0;
}

void MimiTextInternal(unsigned int id, const char *lable, const Vector2 *dimensions,
                      const Vector2 *alignment, const Vector2 *textAlignment)
{
    if (mimiActiveContext == NULL || lable == NULL) return;
    if (dimensions == NULL) dimensions = &mimiFallbackWidgetDimensions;
    if (alignment == NULL) alignment = &mimiFallbackAlignment;
    if (textAlignment == NULL) textAlignment = &mimiFallbackAlignment;

    SDL_FRect rectangle = MimiComputeWidgetRectangle(mimiActiveContext, dimensions, alignment, 1);

    MimiRenderText(mimiActiveContext->renderer, &mimiTextCache, mimiActiveContext->currentFont,
                   lable, mimiActiveContext->currentTheme->colorC, &rectangle, textAlignment);
}

void MimiSpacingInternal(unsigned int id, const Vector2 *dimensions)
{
    if (mimiActiveContext == NULL) return;
    if (dimensions == NULL) dimensions = &mimiFallbackSpacingDimensions;
    mimiActiveContext->cursor.y += dimensions->y;
}
