#include "shapes.h"
#include "gfx.h"

void gfx::render_rect(renderer renderer, vec2 pt, float w, float h) {
    assert(renderer.base != nullptr && renderer.dpi != 0);

    // Adjust for DPI
    pt = px_actual(renderer, pt);
    w = px_actual(renderer, w);
    h = px_actual(renderer, h);

    // Draw rectangle
    SDL_FRect rect = { pt.x, pt.y, w, h };
    SDL_RenderFillRect(renderer.base, &rect);
}

void gfx::render_circle(renderer renderer, vec2 c, float r) {
    assert(renderer.base != nullptr && renderer.dpi != 0);

    // Adjust for DPI
    c = px_actual(renderer, c);
    r = px_actual(renderer, r);

    // Draw circle
    for (int y = -r; y <= (int)r; ++y) {
        int x = static_cast<int>(std::round(std::sqrt(r * r - y * y)));
        SDL_RenderLine(renderer.base, c.x - x, c.y + y, c.x + x, c.y + y);
    }
}
