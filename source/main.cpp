#include "common/pool/pool.h"
#include "common/random/random.h"
#include "game/game.h"

int main() {
    // Initialization
    pool::initialize();
    rng::initialize();

    // Run game
    int exit_code = 0;
    Game game;
    if (game.initialize()) {
        exit_code = game.run();
    } else exit_code = 1;

    // Exit main process
    pool::terminate();
    return exit_code;
}
