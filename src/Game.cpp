#include <SDL.h>
#include <SDL_filesystem.h>
#include <SDL_keycode.h>
#include <SDL_log.h>
#include <SDL_render.h>
#include <SDL_ttf.h>
#include <chrono>
#include <cstdlib>
#include <memory.h>
#include <memory>
#include <string>

#include "Game.hpp"
#include "Snake.hpp"
#include "Renderer.hpp"
#include "Config.hpp"
#include "TextRenderer.hpp"

namespace {

constexpr Pos START_POS = {Config::LOGICAL_WIDTH/2,Config::LOGICAL_HEIGHT/2};

// ----------------------- FRAME RATE ----------------------- 
constexpr double kFixedTimeStep = 1.0 / 10.0; // Game logic runs at 10 updates/s
constexpr double kMaxFrameTime  = 0.25;       // Clamp to avoid the "spiral of death"
}

Game::Game() : _snake(START_POS), _fruit() {};

void Game::run() {

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
        printf("SDL could not initialize! SDL Error: %s\n", SDL_GetError());

    Renderer window("SDL Window", Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT, Config::LOGICAL_WIDTH, Config::LOGICAL_HEIGHT);
    SDL_Renderer* renderer = window.GetRenderer();

    if (renderer == NULL)
        printf("Renderer could not be created! SDL Error: %s\n", SDL_GetError());

    if (TTF_Init() < 0) SDL_Log("Error on TTF: %s", TTF_GetError());

    char* base = SDL_GetBasePath();
    const std::string dir = base ? base : "";
    SDL_free(base);

    _text = std::make_unique<TextRenderer>(dir + "assets/fonts/ARCADECLASSIC.TTF", 16);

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
            update();
            accumulator -= kFixedTimeStep;
            render(renderer);
        }
    }

    _text.reset();
    TTF_Quit();
    window.close();
}

void Game::processInput(SDL_Event event) {

    if (event.type == SDL_QUIT) _running = false;
    else if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {

        if (_state == State::MENU) {
            _state = State::PLAYING;
            return;
        }

        if (_state == State::GAME_OVER) {
            if (event.key.keysym.sym == SDLK_r) reset();
            else if (event.key.keysym.sym == SDLK_ESCAPE) _running = false;
            return;
        }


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

void Game::update() {
    

    if(_state != State::PLAYING) return;

    _snake.move();

    if (hitsWall() || _snake.hitsSelf()) {
        _state = State::GAME_OVER;
        return;
    }

    if (hitsFruit()) {
        _fruit.setNewPos();
        _snake.eat();
        _score++;
    }
}

void Game::reset() {

    _snake = Snake(START_POS);
    _fruit.setNewPos();
    _score = 0;
    _state = State::PLAYING;
}

void Game::render(SDL_Renderer* renderer) {

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    if (_state == State::MENU) {
        _text->drawCentered(renderer, "PRESS ANYTHING", Config::HUD_HEIGHT + 120);
        _text->drawCentered(renderer, "TO START", Config::HUD_HEIGHT + 140);
    }
    else {
        renderField(renderer);
        _text->drawCentered(renderer, std::to_string(_score), 0);
        
        if(_state == State::GAME_OVER)
            _text->drawCentered(renderer, "GAME OVER", Config::HUD_HEIGHT + 120);
    }

    SDL_RenderPresent(renderer);
}

void Game::renderField(SDL_Renderer* renderer) {

    SDL_Rect screen;
    SDL_RenderGetViewport(renderer, &screen);

    const SDL_Rect hud{screen.x, screen.y + Config::HUD_HEIGHT, Config::LOGICAL_WIDTH, Config::LOGICAL_HEIGHT};
    SDL_RenderSetViewport(renderer, &hud);
    
    SDL_SetRenderDrawColor(renderer, 0, 90, 0, 255);
    const SDL_Rect gameArea{0, 0, Config::LOGICAL_WIDTH, Config::LOGICAL_HEIGHT};
    SDL_RenderFillRect(renderer, &gameArea);

    _snake.draw(renderer);
    _fruit.draw(renderer);

    SDL_RenderSetViewport(renderer, &screen);
}

bool Game::hitsWall() const {

    const Body& head = _snake.getHead();
    const Pos pos = head.getPos();

    return (pos.x < 0 ) || (pos.x + Config::CELL_SIZE > Config::LOGICAL_WIDTH) ||
            (pos.y < 0 ) || (pos.y + Config::CELL_SIZE > Config::LOGICAL_HEIGHT);
}

bool Game::hitsFruit() const {

    const Body& head = _snake.getHead();
    const Pos head_pos = head.getPos();
    const Pos fruit_pos = _fruit.getPos();

    return head_pos == fruit_pos;
}
