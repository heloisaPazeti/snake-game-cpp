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

    bool move();
    bool getHasUpdated() const;

    const Body& getHead() const { return _body.front(); }

    void eat();
    void draw(SDL_Renderer* renderer);
    void updateDirection(Config::Direction direction);

};
