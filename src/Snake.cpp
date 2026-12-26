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

Snake::Snake(Pos start_pos) 
{
    _body.push_back(Body(start_pos));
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

void Snake::eat() {

    _body.push_back(Body(_body.back().getPos()));
}

void Snake::move() {
    
    Body new_head = _body.front();
    new_head.move(_direction);

    _body.insert(_body.begin(), new_head);
    _body.pop_back();

    _has_updated = false;
}

bool Snake::hitsSelf() const {

    const Pos head_pos = _body.front().getPos();

    for (int i = 1; i < _body.size(); i++) {
        if(_body[i].getPos() == head_pos)
            return true;
    }

    return false;
}

bool Snake::getHasUpdated() const { return _has_updated; }
