#include "Renderer.hpp"
#include "Config.hpp"
#include <SDL.h>
#include <SDL_hints.h>
#include <SDL_render.h>
#include <SDL_video.h>
#include <cstdio>

Renderer::Renderer(const char* title, int windowWidth, int windowHeight, int logicalWidth, int logicalHeight) : window(NULL), renderer(NULL)
{
    // Nearest-neighbor scaling keeps pixels sharp.
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, 0);

    window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

    if (window == NULL) 
        printf("SDL could not create window! SDL Error: %s\n", SDL_GetError());

    // PRESENTVSYNC -> RenderPresent waits for monitor -> not waste CPU
    renderer = SDL_CreateRenderer(window, -1,SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (renderer == NULL)
        printf("SDL could not create renderer! SDL Error: %s\n", SDL_GetError());

    SDL_RenderSetLogicalSize(renderer, logicalWidth, logicalHeight + Config::HUD_HEIGHT);
    SDL_RenderSetIntegerScale(renderer, SDL_TRUE);
}

SDL_Renderer* Renderer::GetRenderer()
{
    return renderer;
}

void Renderer::close() 
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    renderer = NULL;
    window = NULL;

    SDL_Quit();
}
