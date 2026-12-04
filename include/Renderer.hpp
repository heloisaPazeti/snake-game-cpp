#pragma once

#include <SDL.h>
#include <SDL_image.h>

class Renderer {

public:
    // window values are the actual size
    // logical values are to scale to the game's resolution
    Renderer(const char* title, int windowWidth, int windowHeight, int logicalWidth, int logicalHeight);
    SDL_Renderer* GetRenderer();
    void close();
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
};
