
#include "Fruit.hpp"
#include "Config.hpp"
#include "Pos.hpp"
#include <SDL.h>
#include <SDL_render.h>
#include <random>

namespace {
    
    std::mt19937 & randomEngine() {
        static std::mt19937 engine{std::random_device{}()};
        return engine;
    }

    Pos randomPos() {
        std::uniform_int_distribution<int> dist(0, Config::LOGICAL_WIDTH/Config::CELL_SIZE - 1);
        const int x = Config::CELL_SIZE * dist(randomEngine());

        std::uniform_int_distribution<int> size(0, Config::LOGICAL_HEIGHT/Config::CELL_SIZE - 1);
        const int y = Config::CELL_SIZE * size(randomEngine());

        return Pos {x, y};
    }
}


Fruit::Fruit() { setNewPos(); }

void Fruit::setNewPos() {

    _pos = randomPos();
}

void Fruit::draw(SDL_Renderer* renderer) {

    SDL_SetRenderDrawColor(renderer, 242, 64, 64, 255);
    const SDL_Rect bodyPart{_pos.x, _pos.y, Config::CELL_SIZE, Config::CELL_SIZE};
    SDL_RenderFillRect(renderer, &bodyPart);
}
