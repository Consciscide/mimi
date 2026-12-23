#ifndef HEADER_MIMI
#define HEADER_MIMI

#include "math.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#define MAX_CACHED_TEXTS 128
#define MAX_TEXT_LENGTH  64

typedef struct
{
    char text[MAX_TEXT_LENGTH];
    TTF_Font *font;
    SDL_Texture *texture;
    int w, h;

} MimiCachedText;

typedef struct
{
    MimiCachedText items[MAX_CACHED_TEXTS];
    int count;

} MimiTextCache;

typedef struct
{
    SDL_Color colorT;
    SDL_Color colorA;
    SDL_Color colorB;
    SDL_Color colorC;
    SDL_Color colorD;
    SDL_Color colorE;
    SDL_Color colorF;

} MimiTheme;

typedef enum
{
    MIMI_EVENT_PRESS,
    MIMI_EVENT_LIFT,

} MimiEvent;

typedef enum
{
    MIMI_DIRECTION_LEFT,
    MIMI_DIRECTION_DOWN,
    MIMI_DIRECTION_UP,
    MIMI_DIRECTION_RIGHT

} MimiDirection;

#define MIMI_MAX_FONT_STACK   16
#define MIMI_MAX_THEME_STACK  16
#define MIMI_MAX_WIDGET_STACK 512

typedef struct
{
    SDL_Renderer *renderer;
    Vector2 cursor;

    unsigned int fontStackCount;
    TTF_Font *defaultFont;
    TTF_Font *currentFont;
    TTF_Font *fontStack[MIMI_MAX_FONT_STACK];

    unsigned int themeStackCount;
    MimiTheme *defaultTheme;
    MimiTheme *currentTheme;
    MimiTheme *themeStack[MIMI_MAX_THEME_STACK];

} MimiContext;

// Context
extern MimiContext *mimiActiveContext;

extern Vector2 mimiFallbackContextPosition;
extern MimiTheme mimiFallbackTheme;

void MimiBegin(SDL_Renderer *renderer, Vector2 *cursor, TTF_Font *font, MimiTheme *theme);
void MimiEnd(void);

void MimiFontBegin(TTF_Font *font);
void MimiFontEnd(void);

void MimiThemeBegin(MimiTheme *theme);
void MimiThemeEnd(void);

void MimiSetup(void);
void MimiClean(void);

// Event
extern Vector2 mimiFocusableWidgets[MIMI_MAX_WIDGET_STACK];
extern unsigned int mimiActiveWidgets[MIMI_MAX_WIDGET_STACK];

extern int mimiPressedWidget;
extern int mimiFocusedWidget;
extern int mimiTriggeredWidget;

void MimiNavigate(MimiDirection direction);
void MimiProcessEvent(MimiEvent event);

// Layout
SDL_FRect MimiComputeWidgetRectangle(MimiContext *context, const Vector2 *dimensions,
                                     const Vector2 *alignment, unsigned int shouldAdvanceCursor);
void MimiRefreshActiveWidgets(void);
void MimiRegisterFocusableWidget(unsigned int id, SDL_FRect *rectangle);

// Rendering
extern MimiTextCache mimiTextCache;

void MimiRenderText(SDL_Renderer *renderer, MimiTextCache *cache, TTF_Font *font, const char *text,
                    SDL_Color color, SDL_FRect *rectangle, const Vector2 *alignment);
SDL_Texture *MimiGetCachedText(SDL_Renderer *renderer, MimiTextCache *textCache, TTF_Font *font,
                               const char *text, Vector2 *outDimensions);
void MimiFreeTextCache(MimiTextCache *textCache);

// Internal Widgets
extern Vector2 mimiFallbackDimensions;
extern Vector2 mimiFallbackWidgetDimensions;
extern Vector2 mimiFallbackBoxDimensions;
extern Vector2 mimiFallbackSpacingDimensions;

extern Vector2 mimiFallbackAlignment;

unsigned int MimiButtonInternal(unsigned int id, const char *lable, const Vector2 *dimensions,
                                const Vector2 *alignment, const Vector2 *textAlignment);
unsigned int MimiCheckboxInternal(unsigned int id, const char *lable, unsigned int *value,
                                  const Vector2 *dimensions, const Vector2 *alignment,
                                  const Vector2 *boxDimensions, const Vector2 *textAlignment);
void MimiTextInternal(unsigned int id, const char *lable, const Vector2 *dimensions,
                      const Vector2 *alignment, const Vector2 *textAlignment);
void MimiSpacingInternal(unsigned int id, const Vector2 *dimensions);

// External Widgets
#define MimiButton(...)   MimiButtonInternal(__COUNTER__, __VA_ARGS__)
#define MimiCheckbox(...) MimiCheckboxInternal(__COUNTER__, __VA_ARGS__)
#define MimiText(...)     MimiTextInternal(__COUNTER__, __VA_ARGS__)
#define MimiSpacing(...)  MimiSpacingInternal(__COUNTER__, __VA_ARGS__)

#endif
