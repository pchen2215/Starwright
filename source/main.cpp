#include "game/game.h"

int main() {
    Game game;
    if (!game.initialize()) {
        return 1;
    } return game.run();
}
