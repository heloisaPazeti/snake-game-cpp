#pragma once

#include <vector>

#include "Body.hpp"
#include "Config.hpp"
#include "Pos.hpp"

class Snake {

private:

    std::vector<Body> _body;

    Config::Direction _direction = Config::Direction::RIGHT;
    bool _has_updated = false;

public:

    Snake(Pos pos);

    bool getHasUpdated() const;
    bool hitsSelf() const;

    const Body& getHead() const { return _body.front(); }

    void move();
    void eat();
    void draw(SDL_Renderer* renderer);
    void updateDirection(Config::Direction direction);

};
