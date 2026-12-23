#pragma once

#include <vector>

#include "Body.hpp"
#include "Config.hpp"

class Snake {

private:

    std::vector<Body> _body;

    Config::Direction _direction = Config::Direction::RIGHT;
    bool _has_updated = false;

public:

    Snake(int start_pos_x, int start_pos_y);
    void draw(SDL_Renderer* renderer);

    void updateDirection(Config::Direction direction);
    bool move();

    bool getHasUpdated() const;
    const Body& getHead() const { return _body.front(); }

};
