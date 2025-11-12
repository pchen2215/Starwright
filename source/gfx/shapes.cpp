#include "shapes.h"
#include "gfx.h"

void gfx::render_rect(renderer renderer, float x, float y, float w, float h) {
    assert(renderer.base != nullptr && renderer.dpi != 0);

    // Adjust for DPI
    x = px_actual(renderer, x);
    y = px_actual(renderer, y);
    w = px_actual(renderer, w);
    h = px_actual(renderer, h);

    // Draw rectangle
    SDL_FRect rect = { x, y, w, h };
    SDL_RenderFillRect(renderer.base, &rect);
}

void gfx::render_circle(renderer renderer, float cx, float cy, float r) {
    assert(renderer.base != nullptr && renderer.dpi != 0);

    // Adjust for DPI
    cx = px_actual(renderer, cx);
    cy = px_actual(renderer, cy);
    r = px_actual(renderer, r);

    // Draw circle
    for (int y = -r; y <= (int)r; ++y) {
        int x = static_cast<int>(std::round(std::sqrt(r * r - y * y)));
        SDL_RenderLine(renderer.base, cx - x, cy + y, cx + x, cy + y);
    }
}
