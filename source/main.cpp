#include "common/random/random.h"
#include "common/thread_pool/thread_pool.h"
#include "game/game.h"
#include "gfx/gfx.h"

int main() {
    // Initialization
    gfx::initialize();
    rng::initialize();
    thread_pool::initialize();

    // Run game
    int exit_code = 0; {
        Game game;
        if (game.initialize()) {
            game.run();
        } else exit_code = 1;
    }

    // Exit main process
    thread_pool::terminate();
    gfx::terminate();
    return exit_code;
}
