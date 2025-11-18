#include "gfx.h"



void gfx::initialize() {
    SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO);
    TTF_Init();
}

void gfx::terminate() {
    TTF_Quit();
    SDL_Quit();
}
