#include "shapes.h"
#include "common/math/math.h"
#include "gfx.h"

static constexpr int VERTEX_BUFFER_CAP = math::pow(2, 11);
static std::array<SDL_FPoint, VERTEX_BUFFER_CAP + 1> vertex_buffer;

/// <summary>
/// Computes the appropriate number of segments to use for rendering an ellipse.
/// </summary>
/// <param name="r">The radius of the ellipse in actual pixels.</param>
/// <returns>The number of segments to use to draw the ellipse.</returns>
static int compute_segments(float r) {
    constexpr int PX_PER_SEGMENT = 16;
    constexpr int MIN_SEGMENTS = 8;
    int segments = std::ceil(2 * std::numbers::pi / asin(PX_PER_SEGMENT / (2 * r)));
    segments = std::clamp(segments, MIN_SEGMENTS, VERTEX_BUFFER_CAP);
    return segments;
}

void gfx::render_line(renderer rnd, float x1, float y1, float x2, float y2) {
    assert(rnd.good());
    CRASH;
}

void gfx::render_rect(renderer rnd, float x, float y, float w, float h) {
    assert(rnd.good());

    // Forward rendering to render_line()
    render_line(rnd, x, y, x + w, y);
    render_line(rnd, x + w, y, x + w, y + h);
    render_line(rnd, x + w, y + h, x, y + h);
    render_line(rnd, x, y + h, x, y);
}

void gfx::render_fill_rect(renderer rnd, float x, float y, float w, float h) {
    assert(rnd.good());

    // Adjust for DPI
    x = px_actual(rnd, x);
    y = px_actual(rnd, y);
    w = px_actual(rnd, w);
    h = px_actual(rnd, h);

    // Create rectangle and render
    SDL_FRect rect = { x, y, w, h };
    SDL_RenderFillRect(rnd.base, &rect);
}

void gfx::render_circle(renderer rnd, float cx, float cy, float r) {
    assert(rnd.good());

    // Adjust for DPI
    cx = px_actual(rnd, cx);
    cy = px_actual(rnd, cy);
    r = px_actual(rnd, r);

    // Compute vertices
    int segments = compute_segments(r);
    float d_theta = 2 * std::numbers::pi / segments;
    vertex_buffer[0] = vertex_buffer[segments] = { cx + r, cy };
    for (int i = 1; i < segments; i++) {
        float theta = i * d_theta;
        vertex_buffer[i] = { cx + r * std::cosf(theta), cy + r * std::sinf(theta) };
    }

    // Render
    SDL_RenderLines(rnd.base, vertex_buffer.data(), segments + 1);
}

void gfx::render_fill_circle(renderer rnd, float cx, float cy, float r) {
    assert(rnd.good());

    // Adjust for DPI
    cx = px_actual(rnd, cx);
    cy = px_actual(rnd, cy);
    r = px_actual(rnd, r);

    // Draw circle
    for (int y = -r; y <= (int)r; ++y) {
        int x = static_cast<int>(std::round(std::sqrt(r * r - y * y)));
        SDL_RenderLine(rnd.base, cx - x, cy + y, cx + x, cy + y);
    }
}

void gfx::render_ellipse(renderer rnd, float cx, float cy, float a, float b, float t) {
    assert(rnd.good());

    // Adjust for DPI
    cx = px_actual(rnd, cx);
    cy = px_actual(rnd, cy);
    a = px_actual(rnd, a);
    b = px_actual(rnd, b);

    // Compute vertices
    int segments = compute_segments(a);
    float d_theta = 2 * std::numbers::pi / segments;
    vertex_buffer[0] = { a, 0 };
    vertex_buffer[segments] = vertex_buffer[0];
    for (int i = 1; i < segments; i++) {
        SDL_FPoint& pt = vertex_buffer[i];
        float theta = i * d_theta;
        pt = { a * std::cosf(theta), b * std::sinf(theta) };
    }

    // Center vertices and set rotation
    t = -t;
    for (int i = 0; i < segments + 1; i++) {
        SDL_FPoint& pt = vertex_buffer[i];
        pt = { cx + pt.x * std::cosf(t) + pt.y * std::sinf(t),
               cy + pt.x * std::sinf(t) - pt.y * std::cosf(t) };
    }

    // Render
    SDL_RenderLines(rnd.base, vertex_buffer.data(), segments + 1);
}
