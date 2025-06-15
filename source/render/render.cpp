#include "render.h"

void render::set_color(SDL_Renderer* r, uint8_t red, uint8_t green,
                       uint8_t blue, uint8_t alpha) {
    SDL_SetRenderDrawColor(r, red, green, blue, alpha);
}

void render::set_color(SDL_Renderer* r, color::rgba color) {
    SDL_SetRenderDrawColor(r, color.r, color.b, color.g, color.a);
}
