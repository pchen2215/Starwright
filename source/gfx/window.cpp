#include "window.h"
#include <SDL3/SDL.h>

// =======================================================================================

struct windata {
    i32 x = 0;
    i32 y = 0;
    i32 w = 0;
    i32 h = 0;
    bool max = false;
};

std::unordered_map<gfx::winpt, windata> __windata;

// =======================================================================================

gfx::winpt gfx::create_window(const std::string& title, const i32 w, const i32 h) {
    constexpr u64 flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_BORDERLESS |
                          SDL_WINDOW_HIGH_PIXEL_DENSITY;
    winpt win = SDL_CreateWindow(title.c_str(), w, h, flags);
    __windata[win] = { };
    return win;
}

// =======================================================================================

void gfx::destroy_window(winpt win) {
    __windata.erase(win);
    SDL_DestroyWindow(win);
}

// =======================================================================================

gfx::renderer gfx::create_renderer(winpt win) {
    renderer rnd;
    rnd.base = SDL_CreateRenderer(win, nullptr);
    return rnd;
}

// =======================================================================================

bool gfx::win_is_minimized(winpt win) {
    return SDL_GetWindowFlags(win) & SDL_WINDOW_MINIMIZED;
}

// =======================================================================================

bool gfx::win_is_maximized(winpt win) {
    return __windata[win].max;
}

// =======================================================================================

void gfx::win_set_position(winpt win, const i32 x, const i32 y) {
    if (win_is_maximized(win) || win_is_minimized(win)) { return; }
    SDL_SetWindowPosition(win, x, y);
}

// =======================================================================================

void gfx::win_set_size(winpt win, const i32 w, const i32 h) {
    if (win_is_maximized(win) || win_is_minimized(win)) { return; }
    SDL_SetWindowSize(win, w, h);
}

// =======================================================================================

void gfx::win_minimize(winpt win) {
    SDL_MinimizeWindow(win);
}

// =======================================================================================

void gfx::win_maximize(winpt win) {
    if (win_is_maximized(win)) { return; }
    windata& dat = __windata[win];

    i32 x, y, w, h;
    SDL_GetWindowPosition(win, &x, &y);
    SDL_GetWindowSizeInPixels(win, &w, &h);
    dat.x = x;
    dat.y = y;
    dat.w = w;
    dat.h = h;
    dat.max = true;

    SDL_Rect area;
    SDL_GetDisplayUsableBounds(SDL_GetDisplayForWindow(win), &area);
    SDL_SetWindowPosition(win, 0, 0);
    SDL_SetWindowSize(win, area.w, area.h);
}

// =======================================================================================

void gfx::win_restore(winpt win) {
    if (!win_is_maximized(win)) { return; }

    windata& dat = __windata[win];
    dat.max = false;
    SDL_SetWindowSize(win, dat.w, dat.h);
    SDL_SetWindowPosition(win, dat.x, dat.y);
}

// =======================================================================================
