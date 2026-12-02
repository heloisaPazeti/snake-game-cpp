#include <SDL_error.h>
#include <SDL_events.h>
#include <SDL_render.h>
#include <stdio.h>
#include "Renderer.h"

namespace {
constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 960;

constexpr int LOGICAL_WIDTH = 224;
constexpr int LOGICAL_HEIGHT = 256;
}

int main(int /*argc*/, char* /*argv*/[]) {
   
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
        printf("SDL could not initialize! SDL Error: %s\n", SDL_GetError());

    Renderer window("SDL Window", WINDOW_WIDTH, WINDOW_HEIGHT, LOGICAL_WIDTH, LOGICAL_HEIGHT);
    SDL_Renderer* renderer = window.GetRenderer();

    if (renderer == NULL)
        printf("Renderer could not be created! SDL Error: %s\n", SDL_GetError());

    bool gameRunning = true;

    SDL_Event event;

    while(gameRunning){
        while (SDL_PollEvent(&event) != 0) {
            if (event.type == SDL_QUIT) {
                gameRunning = false;
            }
        
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
        const SDL_Rect gameArea{0, 0, LOGICAL_WIDTH, LOGICAL_HEIGHT};
        SDL_RenderFillRect(renderer, &gameArea);

        SDL_RenderPresent(renderer);
    }

    window.close();
    return 0;

}
