#include "game/game.h"
#include "common/async.h"

int main() {
    // Initialization
    async::pool.initialize();

    // Run game
    int exit_code = 0; {
        Game game;
        if (game.initialize()) {
            exit_code = game.run();
        } else exit_code = 1;
    }

    // Exit main process
    async::pool.terminate();
    return exit_code;
}
