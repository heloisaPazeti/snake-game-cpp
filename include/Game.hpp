#include <SDL.h>

#include "Snake.hpp"

class Game {
    
public: 

    Game();

    void run();
    void render(SDL_Renderer* renderer);
    void processInput(SDL_Event event);
        
private:

    Snake _snake;
    bool _running = true;
    bool _game_over = false;

    void update();
    bool hitsWall() const;
};
