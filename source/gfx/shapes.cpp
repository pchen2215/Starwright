#include "shapes.h"
#include "common/math/math.h"
#include "gfx.h"

// =======================================================================================

static constexpr i32 BUFFER_CAP = math::pow(2, 12);
static std::vector<SDL_Vertex> vertex_buffer;
static std::vector<i32> index_buffer;

// =======================================================================================

/// <summary>
/// Applies the DPI factor to an arbitrary number of values.
/// </summary>
/// <param name="rnd">The renderer to use.</param>
/// <param name="vals">The values.</param>
template <typename... T>
static void apply_dpi(gfx::renderer rnd, T&... vals) {
    ((vals = gfx::px_actual(rnd, vals)), ...);
}

// =======================================================================================

/// <summary>
/// Renders the current geometry stored by the buffer.
/// </summary>
/// <param name="rnd">The renderer to use.</param>
static void render_buffer_geometry(gfx::renderer rnd) {
    SDL_Vertex* vertices = vertex_buffer.data();
    i32* indices = index_buffer.empty() ? nullptr : index_buffer.data();
    SDL_RenderGeometry(rnd.base, nullptr, vertices, vertex_buffer.size(),
                       indices, index_buffer.size());

    // Clear rendering buffer
    vertex_buffer.clear();
    index_buffer.clear();
}

// =======================================================================================

/// <summary>
/// Finds the appropriate number of segments to use for rendering an ellipse.
/// </summary>
/// <param name="r">The radius of the ellipse in actual pixels.</param>
/// <returns>The number of segments to use to draw the ellipse.</returns>
static i32 compute_segments(const f32 r) {
    return std::clamp<i32>(2 * std::numbers::pi * std::sqrt(r), 16, 128);
}

// =======================================================================================

void gfx::render_line(renderer rnd, f32 x1, f32 y1, f32 x2, f32 y2, f32 t) {
    assert(rnd.good());
    apply_dpi(rnd, x1, y1, x2, y2, t);

    // Fetch color from renderer
    SDL_FColor color = { };
    SDL_GetRenderDrawColorFloat(rnd.base, &color.r, &color.g, &color.b, &color.a);

    // Find direction
    const f32 theta_x = x2 - x1;
    const f32 theta_y = y2 - y1;
    const f32 length = std::hypot(theta_x, theta_y);

    // Create offset
    const f32 offset_x = (-theta_y / length) * t / 2;
    const f32 offset_y = (theta_x / length) * t / 2;

    // Populate buffers
    vertex_buffer.emplace_back(SDL_FPoint(x1 + offset_x, y1 + offset_y), color);
    vertex_buffer.emplace_back(SDL_FPoint(x1 - offset_x, y1 - offset_y), color);
    vertex_buffer.emplace_back(SDL_FPoint(x2 + offset_x, y2 + offset_y), color);
    vertex_buffer.emplace_back(SDL_FPoint(x2 - offset_x, y2 - offset_y), color);
    index_buffer.push_back(0);
    index_buffer.push_back(1);
    index_buffer.push_back(2);
    index_buffer.push_back(1);
    index_buffer.push_back(2);
    index_buffer.push_back(3);

    // Render
    render_buffer_geometry(rnd);
}

// =======================================================================================

void gfx::render_fill_tri(renderer rnd, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3) {
    assert(rnd.good());
    apply_dpi(rnd, x1, y1, x2, y2, x3, y3);

    // Fetch color from renderer
    SDL_FColor color = { };
    SDL_GetRenderDrawColorFloat(rnd.base, &color.r, &color.g, &color.b, &color.a);

    // Render triangle
    const SDL_Vertex tri[3] = {
        { { x1, y1 }, color },
        { { x2, y2 }, color },
        { { x3, y3 }, color }
    };
    SDL_RenderGeometry(rnd.base, nullptr, tri, 3, nullptr, 0);
}

// =======================================================================================
void gfx::render_rect(renderer rnd, f32 x, f32 y, f32 w, f32 h, f32 t) {
    assert(rnd.good());
    apply_dpi(rnd, x, y, w, h, t);

    // Render top line
    SDL_FRect rect = { x - t / 2, y - t / 2, w + t, t };
    SDL_FRect temp = rect;
    SDL_RenderFillRect(rnd.base, &rect);

    // Render left line
    rect.w = t;
    rect.h = h + t;
    SDL_RenderFillRect(rnd.base, &rect);

    // Render right line
    rect.x += w;
    SDL_RenderFillRect(rnd.base, &rect);

    // Render bottom line
    temp.y += h;
    SDL_RenderFillRect(rnd.base, &temp);
}

// =======================================================================================

void gfx::render_fill_rect(renderer rnd, f32 x, f32 y, f32 w, f32 h) {
    assert(rnd.good());
    apply_dpi(rnd, x, y, w, h);
    const SDL_FRect rect = { x, y, w, h };
    SDL_RenderFillRect(rnd.base, &rect);
}

// =======================================================================================

void gfx::render_circle(renderer rnd, f32 cx, f32 cy, f32 r, f32 t) {
    assert(rnd.good());
    apply_dpi(rnd, cx, cy, r, t);

    // Fetch color from renderer
    SDL_FColor color = { };
    SDL_GetRenderDrawColorFloat(rnd.base, &color.r, &color.g, &color.b, &color.a);

    // Compute vertices
    const i32 segments = compute_segments(r);
    const f32 d_theta = 2 * std::numbers::pi / segments;
    const f32 r1 = r + t / 2;
    const f32 r2 = r - t / 2;
    for (i32 i = 0; i < segments + 1; i++) {
        const f32 theta = i * d_theta;
        const f32 cos = std::cosf(theta);
        const f32 sin = std::sinf(theta);

        // Use outer and inner ring of vertices for triangle mesh
        const SDL_FPoint outer = { cx + r1 * cos, cy + r1 * sin };
        const SDL_FPoint inner = { cx + r2 * cos, cy + r2 * sin };
        vertex_buffer.emplace_back(outer, color);
        vertex_buffer.emplace_back(inner, color);
    }

    // Compute indices
    for (i32 i = 0; i < segments * 2; ++i) {
        index_buffer.push_back(i);
        index_buffer.push_back(i + 1);
        index_buffer.push_back(i + 2);
    }

    // Render
    render_buffer_geometry(rnd);
}

// =======================================================================================

void gfx::render_fill_circle(renderer rnd, f32 cx, f32 cy, f32 r) {
    assert(rnd.good());
    apply_dpi(rnd, cx, cy, r);

    // Fetch color from renderer
    SDL_FColor color = { };
    SDL_GetRenderDrawColorFloat(rnd.base, &color.r, &color.g, &color.b, &color.a);

    // Compute vertices
    const i32 segments = compute_segments(r);
    const f32 d_theta = 2 * std::numbers::pi / segments;
    for (i32 i = 0; i < segments + 1; i++) {
        const f32 theta = i * d_theta;
        const f32 cos = std::cosf(theta);
        const f32 sin = std::sinf(theta);
        vertex_buffer.emplace_back(SDL_FPoint(cx + r * cos, cy + r * sin), color);
    }
    vertex_buffer.emplace_back(SDL_FPoint(cx, cy), color);

    // Compute indices
    for (i32 i = 0; i < segments; ++i) {
        index_buffer.push_back(vertex_buffer.size() - 1);
        index_buffer.push_back(i);
        index_buffer.push_back(i + 1);
    }

    // Render
    render_buffer_geometry(rnd);
}

// =======================================================================================

void gfx::render_ellipse(renderer rnd, f32 cx, f32 cy, f32 a, f32 b, f32 th, f32 t) {
    assert(rnd.good());
    apply_dpi(rnd, cx, cy, a, b, t);

    // Fetch color from renderer
    SDL_FColor color = { };
    SDL_GetRenderDrawColorFloat(rnd.base, &color.r, &color.g, &color.b, &color.a);

    // Compute vertices
    const i32 segments = compute_segments(a);
    const f32 d_theta = 2 * std::numbers::pi / segments;
    const f32 a1 = a + t / 2;
    const f32 b1 = b + t / 2;
    const f32 a2 = a - t / 2;
    const f32 b2 = b - t / 2;
    for (i32 i = 0; i < segments + 1; i++) {
        const f32 theta = i * d_theta;
        f32 cos = std::cosf(theta);
        f32 sin = std::sinf(theta);

        // Use outer and inner ring of vertices for triangle mesh
        SDL_FPoint outer = { a1 * cos, b1 * sin };
        SDL_FPoint inner = { a2 * cos, b2 * sin };

        // Center and rotate by given theta
        cos = std::cosf(-th);
        sin = std::sinf(-th);
        outer = { cx + outer.x * cos + outer.y * sin, cy + outer.x * sin - outer.y * cos };
        inner = { cx + inner.x * cos + inner.y * sin, cy + inner.x * sin - inner.y * cos };

        // Add vertices to buffer
        vertex_buffer.emplace_back(outer, color);
        vertex_buffer.emplace_back(inner, color);
    }

    // Compute indices
    for (i32 i = 0; i < segments * 2; ++i) {
        index_buffer.push_back(i);
        index_buffer.push_back(i + 1);
        index_buffer.push_back(i + 2);
    }

    // Render
    render_buffer_geometry(rnd);
}

// =======================================================================================
