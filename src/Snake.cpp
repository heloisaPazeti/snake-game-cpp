#include "Snake.hpp"
#include "Body.hpp"
#include "Config.hpp"
#include <SDL_log.h>

namespace  {

bool isVertical(Config::Direction dir) {
    if (dir == Config::Direction::UP || dir == Config::Direction::DOWN) {
        return true;
    }
    
    return false;
}
}

Snake::Snake(int start_pos_x, int start_pos_y) 
{
    _body.push_back(Body(start_pos_x, start_pos_y));
}

void Snake::draw(SDL_Renderer* renderer) {

    for (Body body: _body)
        body.draw(renderer);
}

void Snake::updateDirection(Config::Direction direction) {

    if (_has_updated) return;
    if ((isVertical(direction) && !isVertical(_direction)) || (!isVertical(direction) && isVertical(_direction))) {
        _direction = direction;
        _has_updated = true;
    }
}

bool Snake::move() {
    
    _body[0].move(_direction);
    _has_updated = false;

    return true;

}

bool Snake::getHasUpdated() const { return _has_updated; }
