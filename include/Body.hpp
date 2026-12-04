#pragma once

#include "Config.hpp"
#include <SDL.h>
#include <SDL_render.h>

class Body {

private:

    int _x;
    int _y;

public:

    Body(int x, int y);
    void draw(SDL_Renderer* renderer);
    void move(Config::Direction direction);
    
    int getPositionX() const {return _x;};
    int getPositionY() const {return _y;};
};
