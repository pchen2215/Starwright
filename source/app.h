#pragma once

namespace app {

    enum mode: u8 {
        MODE_QUIT = 0,
        MODE_MAIN_MENU,
        MODE_GAME,

        MODE_SANDBOX
    };

    bool init();
    void deinit();

    int run();

}
