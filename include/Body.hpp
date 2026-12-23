#pragma once

#include "Config.hpp"
#include "Pos.hpp"
#include <SDL.h>
#include <SDL_render.h>

class Body {

private:

    Pos _pos;

public:

    Body(Pos pos);
    void draw(SDL_Renderer* renderer);
    void move(Config::Direction direction);
    
    Pos getPos() const { return _pos; };
};
