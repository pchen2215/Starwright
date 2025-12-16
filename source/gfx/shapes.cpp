#include "shapes.h"
#include "gfx.h" // For gfx::px_actual()

void gfx::render_line(renderer renderer, float x1, float y1, float x2, float y2) {
    assert(renderer.good());
    CRASH;
}

void gfx::render_rect(renderer renderer, float x, float y, float w, float h) {
    assert(renderer.good());

    // Forward rendering to render_line()
    render_line(renderer, x, y, x + w, y);
    render_line(renderer, x + w, y, x + w, y + h);
    render_line(renderer, x + w, y + h, x, y + h);
    render_line(renderer, x, y + h, x, y);
}

void gfx::render_fill_rect(renderer renderer, float x, float y, float w, float h) {
    assert(renderer.good());

    // Adjust for DPI
    x = px_actual(renderer, x);
    y = px_actual(renderer, y);
    w = px_actual(renderer, w);
    h = px_actual(renderer, h);

    // Create rectangle and render
    SDL_FRect rect = { x, y, w, h };
    SDL_RenderFillRect(renderer.base, &rect);
}

#include "common/math/math.h" // TEMP
void gfx::render_circle(renderer renderer, float cx, float cy, float r) {
    assert(renderer.good());

    // Adjust for DPI
    cx = px_actual(renderer, cx);
    cy = px_actual(renderer, cy);
    r = px_actual(renderer, r);

    // Draw circle
    constexpr int SEGMENTS = math::pow(2, 10);
    constexpr float DELTA_THETA = 2 * std::numbers::pi / SEGMENTS;
    static std::array<SDL_FPoint, SEGMENTS + 1> vertices;
    vertices.front() = vertices.back() = { cx + r, cy };
    for (int i = 1; i < SEGMENTS; i++) {
        float theta = i * DELTA_THETA;
        vertices[i] = { cx + r * std::cosf(theta), cy + r * std::sinf(theta) };
    }
    SDL_RenderLines(renderer.base, vertices.data(), SEGMENTS + 1);
}

void gfx::render_fill_circle(renderer renderer, float cx, float cy, float r) {
    assert(renderer.good());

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
