#pragma once

#include <SDL.h>
#include <memory>

#include "Snake.hpp"
#include "Fruit.hpp"
#include "TextRenderer.hpp"

class Game {
    
public: 

    Game();

    void run();
        
private:

    enum class State { MENU, PLAYING, GAME_OVER};
    State _state = State::MENU;

    Snake _snake;
    Fruit _fruit;
    bool _running = true;
    int _score = 0;

    void update();
    void reset();
    void render(SDL_Renderer* renderer);
    void renderField(SDL_Renderer* renderer);
    void processInput(SDL_Event event);

    bool hitsWall() const;
    bool hitsFruit() const;

    std::unique_ptr<TextRenderer> _text;
};
