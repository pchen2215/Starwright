#include "render.h"

void render::set_color(SDL_Renderer* r, uint8 red, uint8 green,
                       uint8 blue, uint8 alpha) {
    SDL_SetRenderDrawColor(r, red, green, blue, alpha);
}

void render::set_color(SDL_Renderer* r, color::rgba color) {
    SDL_SetRenderDrawColor(r, color.r, color.b, color.g, color.a);
}
