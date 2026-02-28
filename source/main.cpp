#include "game.h"
#include "gfx/gfx.h"
#include <exl/thread_pool.h>
#include <SDL3/SDL_main.h>

// =======================================================================================

i32 main(i32, char**) {
    // Initialization
    gfx::initialize();
    exl::thread_pool tp;

    { // Launch thread pool
        const u32 p = std::thread::hardware_concurrency();
        if (p > 3) { tp.start(p - 3); }
    }

    i32 exit_code = EXIT_SUCCESS;
    { // Run game
        game g;
        if (g.init()) {
            g.run(tp.num_workers() == 0 ? nullptr : &tp);
        } else exit_code = EXIT_FAILURE;
    }

    // Exit main process
    tp.terminate();
    gfx::terminate();
    return exit_code;
}

// =======================================================================================
