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

    unsigned int hasNextPosition;
    Vector2 nextPosition;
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

extern Vector2 mimiFallbackPosition;
extern MimiTheme mimiFallbackTheme;

void MimiBegin(SDL_Renderer *renderer, Vector2 *cursor, TTF_Font *font, MimiTheme *theme);
void MimiEnd(void);

void MimiSetCursorPosition(Vector2 *position);
void MimiSetNextWidgetPosition(Vector2 *position);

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
void MimiRefreshActiveWidgets(void);

// Rendering
extern MimiTextCache mimiTextCache;

SDL_Texture *MimiGetCachedText(SDL_Renderer *renderer, MimiTextCache *textCache, TTF_Font *font,
                               const char *text, Vector2 *outDimensions);
void MimiFreeTextCache(MimiTextCache *textCache);

// Internal Widgets
unsigned int MimiButtonInternal(unsigned int id, const char *lable, const Vector2 *dimensions,
                                const Vector2 *alignment, const Vector2 *textAlignment);
void MimiTextInternal(unsigned int id, const char *lable, const Vector2 *dimensions,
                      const Vector2 *alignment, const Vector2 *textAlignment);
void MimiSpacingInternal(unsigned int id, const Vector2 *dimensions);

// External Widgets
#define MimiButton(lable, ...) MimiButtonInternal(__COUNTER__, lable, __VA_ARGS__)
#define MimiText(lable, ...)   MimiTextInternal(__COUNTER__, lable, __VA_ARGS__)
#define MimiSpacing(...)       MimiSpacingInternal(__COUNTER__, __VA_ARGS__)

// Mimi Dimension Values
static const Vector2 mimiDimensionAA = {0.0f, 0.0f};
static const Vector2 mimiDimensionAB = {0.0f, 12.0f};
static const Vector2 mimiDimensionAC = {0.0f, 24.0f};
static const Vector2 mimiDimensionAD = {0.0f, 32.0f};
static const Vector2 mimiDimensionAE = {0.0f, 48.0f};
static const Vector2 mimiDimensionAF = {0.0f, 72.0f};

static const Vector2 mimiDimensionBA = {64.0f, 0.0f};
static const Vector2 mimiDimensionBB = {64.0f, 12.0f};
static const Vector2 mimiDimensionBC = {64.0f, 24.0f};
static const Vector2 mimiDimensionBD = {64.0f, 32.0f};
static const Vector2 mimiDimensionBE = {64.0f, 48.0f};
static const Vector2 mimiDimensionBF = {64.0f, 72.0f};

static const Vector2 mimiDimensionCA = {128.0f, 0.0f};
static const Vector2 mimiDimensionCB = {128.0f, 12.0f};
static const Vector2 mimiDimensionCC = {128.0f, 24.0f};
static const Vector2 mimiDimensionCD = {128.0f, 32.0f};
static const Vector2 mimiDimensionCE = {128.0f, 48.0f};
static const Vector2 mimiDimensionCF = {128.0f, 72.0f};

static const Vector2 mimiDimensionDA = {192.0f, 0.0f};
static const Vector2 mimiDimensionDB = {192.0f, 12.0f};
static const Vector2 mimiDimensionDC = {192.0f, 24.0f};
static const Vector2 mimiDimensionDD = {192.0f, 32.0f};
static const Vector2 mimiDimensionDE = {192.0f, 48.0f};
static const Vector2 mimiDimensionDF = {192.0f, 72.0f};

static const Vector2 mimiDimensionEA = {228.0f, 0.0f};
static const Vector2 mimiDimensionEB = {288.0f, 12.0f};
static const Vector2 mimiDimensionEC = {288.0f, 24.0f};
static const Vector2 mimiDimensionED = {288.0f, 32.0f};
static const Vector2 mimiDimensionEE = {288.0f, 48.0f};
static const Vector2 mimiDimensionEF = {288.0f, 72.0f};

static const Vector2 mimiDimensionFA = {432.0f, 0.0f};
static const Vector2 mimiDimensionFB = {432.0f, 12.0f};
static const Vector2 mimiDimensionFC = {432.0f, 24.0f};
static const Vector2 mimiDimensionFD = {432.0f, 32.0f};
static const Vector2 mimiDimensionFE = {432.0f, 48.0f};
static const Vector2 mimiDimensionFF = {432.0f, 72.0f};

// Mimi Alignment Values
static const Vector2 mimiAlignmentAA = {1.0f, 1.0f};
static const Vector2 mimiAlignmentAC = {1.0f, 0.5f};
static const Vector2 mimiAlignmentAB = {1.0f, 0.0f};

static const Vector2 mimiAlignmentCA = {0.5f, 1.0f};
static const Vector2 mimiAlignmentCC = {0.5f, 0.5f};
static const Vector2 mimiAlignmentCB = {0.5f, 0.0f};

static const Vector2 mimiAlignmentBA = {0.0f, 1.0f};
static const Vector2 mimiAlignmentBB = {0.0f, 0.0f};
static const Vector2 mimiAlignmentBC = {0.0f, 0.5f};

#endif
