#include "game.h"
#include "gfx/gfx.h"
#include <SDL3/SDL_main.h>

// =======================================================================================

i32 main(i32, char**) {
    // Initialization
    gfx::init();

    i32 exit_code = EXIT_SUCCESS;
    { // Run game
        game g;
        if (g.init()) {
            g.run();
        } else exit_code = EXIT_FAILURE;
    }

    // Exit main process
    gfx::deinit();
    return exit_code;
}

// =======================================================================================
