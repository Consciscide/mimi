#ifndef HEADER_AST
#define HEADER_AST

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

extern TTF_Font *defaultFont;

int AssetSetup(void);
void AssetClean(void);

#endif
