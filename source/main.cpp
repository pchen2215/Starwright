#include "common/pool/pool.h"
#include "common/random/random.h"
#include "common/thread_pool/thread_pool.h"
#include "game/game.h"

int main() {
    // Initialization
    rng::initialize();
    thread_pool::initialize();


    // Run game
    int exit_code = 0;
    Game game;
    if (game.initialize()) {
        exit_code = game.run();
    } else exit_code = 1;

    // Exit main process
    thread_pool::terminate();
    return exit_code;
}
