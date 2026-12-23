
#include "Body.hpp"
#include "Config.hpp"
#include "Pos.hpp"
#include <SDL_log.h>
#include <SDL_stdinc.h>
#include <SDL_surface.h>

Body::Body(Pos pos) : _pos(pos) {}

void Body::draw(SDL_Renderer* renderer) {

    SDL_SetRenderDrawColor(renderer, 20, 26, 20, 255);
    const SDL_Rect bodyPart{_pos.x, _pos.y, Config::CELL_SIZE, Config::CELL_SIZE};
    SDL_RenderFillRect(renderer, &bodyPart);
}

void Body::move(Config::Direction direction) {

    switch (direction) {

        case Config::Direction::UP:
            _pos.y -= Config::CELL_SIZE;
            break;
        case Config::Direction::DOWN:
            _pos.y += Config::CELL_SIZE;
            break;
        case Config::Direction::LEFT:
            _pos.x -= Config::CELL_SIZE;
            break;
        case Config::Direction::RIGHT:
            _pos.x += Config::CELL_SIZE;
            break;
    
    }
}
