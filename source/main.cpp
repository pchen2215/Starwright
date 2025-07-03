#include "game/game.h"
#include "common/async/async.h"

int main() {
    // Initialize systems
    if (!async::initialize()) { return 1; }

    // Run game
    int exit_code = 0; {
        Game game;
        if (game.initialize()) {
            exit_code = game.run();
        } else exit_code = 1;
    }

    // Exit main process
    async::terminate();
    return exit_code;
}
