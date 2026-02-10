#include "game.h"
#include "gfx/gfx.h"
#include <ezlib/thread_pool.h>
#include <SDL3/SDL_main.h>

int main(int, char**) {
    // Initialization
    gfx::initialize();
    ez::thread_pool tp;
    tp.start(std::thread::hardware_concurrency());

    int exit_code = EXIT_SUCCESS;
    { // Run game
        Game game;
        if (game.initialize()) {
            game.run(&tp);
        } else exit_code = EXIT_FAILURE;
    }

    // Exit main process
    tp.terminate();
    gfx::terminate();
    return exit_code;
}
