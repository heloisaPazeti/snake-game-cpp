#include <SDL.h>
#include <chrono>

#include "Game.hpp"
#include "Snake.hpp"
#include "Renderer.hpp"

namespace {

// ----------------------- WINDOW ----------------------- 
constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 960;

constexpr int LOGICAL_WIDTH = 224;
constexpr int LOGICAL_HEIGHT = 256;

// ----------------------- FRAME RATE ----------------------- 
constexpr double kFixedTimeStep = 1.0 / 10.0; // Game logic runs at 10 updates/s
constexpr double kMaxFrameTime  = 0.25;       // Clamp to avoid the "spiral of death"
}

Game::Game() : _snake(LOGICAL_WIDTH/2,LOGICAL_HEIGHT/2) {};

void Game::run() {

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
        printf("SDL could not initialize! SDL Error: %s\n", SDL_GetError());

    Renderer window("SDL Window", WINDOW_WIDTH, WINDOW_HEIGHT, LOGICAL_WIDTH, LOGICAL_HEIGHT);
    SDL_Renderer* renderer = window.GetRenderer();

    if (renderer == NULL)
        printf("Renderer could not be created! SDL Error: %s\n", SDL_GetError());

    using Clock = std::chrono::steady_clock;

    auto previousTime  = Clock::now();
    double accumulator = 0.0;


    SDL_Event event;
    while (_running) {

        const auto currentTime = Clock::now();
        double frameTime       = std::chrono::duration<double>(currentTime - previousTime).count();
        previousTime           = currentTime;

        frameTime = std::min(frameTime, kMaxFrameTime);
        accumulator += frameTime;


        while (SDL_PollEvent(&event) != 0)
            processInput(event);

        while (accumulator >= kFixedTimeStep) {
            _snake.move();
            accumulator -= kFixedTimeStep;
            render(renderer);
        }
    }

    window.close();
}

void Game::processInput(SDL_Event event) {

    if (event.type == SDL_QUIT) {
        _running = false;
    }
    else if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
        switch (event.key.keysym.sym) {
            case SDLK_UP:
            case SDLK_w:
                _snake.updateDirection(Config::Direction::UP);
                break;
            case SDLK_DOWN:
            case SDLK_s:
                _snake.updateDirection(Config::Direction::DOWN);
                break;
            case SDLK_LEFT:
            case SDLK_a:
                _snake.updateDirection(Config::Direction::LEFT);
                break;
            case SDLK_RIGHT:
            case SDLK_d:
                _snake.updateDirection(Config::Direction::RIGHT);
                break;
        }
    }
}

void Game::render(SDL_Renderer* renderer) {

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
    const SDL_Rect gameArea{0, 0, LOGICAL_WIDTH, LOGICAL_HEIGHT};
    SDL_RenderFillRect(renderer, &gameArea);

    _snake.draw(renderer);

    SDL_RenderPresent(renderer);
}
