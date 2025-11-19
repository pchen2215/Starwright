#include "gfx.h"

static std::array<SDL_Cursor*, SDL_SYSTEM_CURSOR_COUNT> CURSORS;

void gfx::initialize() {
    SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO);
    TTF_Init();

    // Create cursors
    for (int i = 0; i < SDL_SYSTEM_CURSOR_COUNT; i++) {
        CURSORS[i] = SDL_CreateSystemCursor((SDL_SystemCursor)i);
    }
}

void gfx::terminate() {
    TTF_Quit();
    SDL_Quit();

    // Destroy cursors
    for (SDL_Cursor* cursor: CURSORS) { SDL_DestroyCursor(cursor); }
}

void gfx::set_cursor(SDL_SystemCursor cursor) {
    SDL_SetCursor(CURSORS[cursor]);
}
