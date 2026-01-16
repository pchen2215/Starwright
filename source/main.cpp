#include "common/thread_pool/thread_pool.h"
#include "game.h"
#include "gfx/gfx.h"
#include <SDL3/SDL_main.h>

int main(int, char**) {
    // Initialization
    gfx::initialize();
    thread_pool::initialize();

    // Run game
    int exit_code = 0; {
        Game game;
        if (game.initialize()) {
            game.run();
        }
        else exit_code = 1;
    }

    // Exit main process
    thread_pool::terminate();
    gfx::terminate();
    return exit_code;
}
