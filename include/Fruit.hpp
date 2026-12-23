#pragma once

#include "Pos.hpp"

#include <SDL.h>
#include <SDL_render.h>

class Fruit {

private:
    Pos _pos;

public:

    Fruit();
    Pos getPos() const { return _pos; };
    void setNewPos();
    void draw(SDL_Renderer* renderer);
    
};
