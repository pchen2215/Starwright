#include "app.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_TTF/SDL_ttf.h>

// ========================================================

int main(int, char**) {
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    TTF_Init();

    int exit_code = EXIT_FAILURE;
    if (app::init()) {
        exit_code = app::run();
        app::deinit();
    }

    TTF_Quit();
    SDL_Quit();
    return exit_code;
}

// ========================================================
