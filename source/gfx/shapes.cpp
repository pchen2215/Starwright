#include "shapes.h"
#include "gfx.h" // For gfx::px_actual()

void gfx::render_line(renderer renderer, float x1, float y1, float x2, float y2, float t) {
    assert(t > 0);
    CRASH;
}

void gfx::render_rect(renderer renderer, float x, float y, float w, float h, float t) {
    assert(renderer.base != nullptr && renderer.dpi != 0);

    // Forward rendering to render_line()
    render_line(renderer, x, y, x + w, y, t);
    render_line(renderer, x + w, y, x + w, y + h, t);
    render_line(renderer, x + w, y + h, x, y + h, t);
    render_line(renderer, x, y + h, x, y, t);
}

void gfx::render_fill_rect(renderer renderer, float x, float y, float w, float h) {
    assert(renderer.base != nullptr && renderer.dpi != 0);

    // Adjust for DPI
    x = px_actual(renderer, x);
    y = px_actual(renderer, y);
    w = px_actual(renderer, w);
    h = px_actual(renderer, h);

    // Create rectangle and render
    SDL_FRect rect = { x, y, w, h };
    SDL_RenderFillRect(renderer.base, &rect);
}

void gfx::render_fill_circle(renderer renderer, float cx, float cy, float r) {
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
