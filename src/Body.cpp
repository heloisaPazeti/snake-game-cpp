
#include "Body.hpp"
#include "Config.hpp"
#include <SDL_log.h>
#include <SDL_stdinc.h>
#include <SDL_surface.h>

Body::Body(int x, int y) : _x(x), _y(y) {}

void Body::draw(SDL_Renderer* renderer) {

    SDL_SetRenderDrawColor(renderer, 20, 26, 20, 255);
    const SDL_Rect bodyPart{_x, _y, Config::CELL_SIZE, Config::CELL_SIZE};
    SDL_RenderFillRect(renderer, &bodyPart);
}

void Body::move(Config::Direction direction) {

    switch (direction) {

        case Config::Direction::UP:
            _y -= Config::CELL_SIZE;
            break;
        case Config::Direction::DOWN:
            _y += Config::CELL_SIZE;
            break;
        case Config::Direction::LEFT:
            _x -= Config::CELL_SIZE;
            break;
        case Config::Direction::RIGHT:
            _x += Config::CELL_SIZE;
            break;
    
    }
}
