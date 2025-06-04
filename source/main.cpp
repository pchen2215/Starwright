#include "game/game.h"
#include <SDL3/SDL.h>

int main() {
    // Initialize SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) { return 1; }

    // Run game
    Game game;
    if (!game.initialize()) {
        return 1;
    } else return game.run();
}
