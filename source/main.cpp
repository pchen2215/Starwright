#include "game/game.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

int main() {
    // Initialize systems
    if (!SDL_Init(SDL_INIT_VIDEO)) { return 1; }
    if (!TTF_Init()) { return 1; }

    // Run game in block scope
    int exit_code = -1; {
        Game game;
        if (!game.initialize()) {
            return 1;
        } else exit_code = game.run();
    }

    // Deinitialize systems
    TTF_Quit();
    SDL_Quit();
    return exit_code;
}
