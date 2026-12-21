#include "ast.h"

TTF_Font *defaultFont = NULL;

extern unsigned char _binary_ast_JetBrainsMonoNerdFont_Regular_ttf_start[];
extern unsigned char _binary_ast_JetBrainsMonoNerdFont_Regular_ttf_end[];

int AssetSetup(void)
{
    size_t size = (size_t)(_binary_ast_JetBrainsMonoNerdFont_Regular_ttf_end -
                           _binary_ast_JetBrainsMonoNerdFont_Regular_ttf_start);
    SDL_IOStream *stream =
        SDL_IOFromConstMem(_binary_ast_JetBrainsMonoNerdFont_Regular_ttf_start, size);
    if (stream == NULL) return 0;

    defaultFont = TTF_OpenFontIO(stream, 1, 16.0f);
    if (defaultFont == NULL) return 0;

    return 1;
}

void AssetClean(void)
{
    if (defaultFont != NULL)
    {
        TTF_CloseFont(defaultFont);
        defaultFont = NULL;
    }
}
