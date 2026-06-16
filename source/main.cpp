#include "game.h"
#include "gfx/gfx.h"
#include <SDL3/SDL_main.h>

// =======================================================================================

i32 main(i32, char**) {
    // Initialization
    gfx::initialize();

    // Run game
    i32 exit_code = EXIT_SUCCESS;
    {
        game g;
        if (g.init()) {
            g.run();
        } else exit_code = EXIT_FAILURE;
    }

    // Exit main process
    gfx::terminate();
    return exit_code;
}

// =======================================================================================
