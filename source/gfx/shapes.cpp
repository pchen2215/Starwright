#include "shapes.h"
#include "common/math/math.h"
#include "gfx.h"

static constexpr int BUFFER_CAP = math::pow(2, 12);
static std::vector<SDL_Vertex> vertex_buffer;
static std::vector<int> index_buffer;

/// <summary>
/// Renders the current geometry stored by the buffer.
/// </summary>
/// <param name="rnd">The renderer to use.</param>
static void render_buffer_geometry(gfx::renderer rnd) {
    SDL_Vertex* vertices = vertex_buffer.data();
    int* indices = index_buffer.data();
    SDL_RenderGeometry(rnd.base, nullptr, vertices, vertex_buffer.size(),
                       indices, index_buffer.size());
}

/// <summary>
/// Clears the buffer.
/// </summary>
static void clear_buffer() {
    vertex_buffer.clear();
    index_buffer.clear();
}

/// <summary>
/// Finds the appropriate number of segments to use for rendering an ellipse.
/// </summary>
/// <param name="r">The radius of the ellipse in actual pixels.</param>
/// <returns>The number of segments to use to draw the ellipse.</returns>
static int num_segments(float r) {
    constexpr int PX_PER_SEGMENT = 16;
    constexpr int MIN_SEGMENTS = 8;
    int segments = std::ceil(2 * std::numbers::pi / asin(PX_PER_SEGMENT / (2 * r)));
    segments = std::clamp(segments, MIN_SEGMENTS, BUFFER_CAP);
    return segments;
}

/// <summary>
/// Renders a line without converting units to logical pixels.
/// </summary>
/// <param name="rnd">The renderer to use.</param>
/// <param name="x1">The x-value of the first point in actual pixels.</param>
/// <param name="y1">The y-value of the first point in actual pixels.</param>
/// <param name="x2">The x-value of the second point in actual pixels.</param>
/// <param name="y2">The y-value of the second point in actual pixels.</param>
/// <param name="t">The thickness of the line in actual pixels.</param>
static void render_line_raw(gfx::renderer rnd, float x1, float y1, float x2, float y2,
                            float t) {
    assert(rnd.good());
    clear_buffer();

    // Fetch color from renderer
    SDL_FColor color = { };
    SDL_GetRenderDrawColorFloat(rnd.base, &color.r, &color.g, &color.b, &color.a);

    // Find direction
    float theta_x = x2 - x1;
    float theta_y = y2 - y1;
    float length = std::hypot(theta_x, theta_y);

    // Find perpendicular direction
    float normal_x = -theta_y / length;
    float normal_y = theta_x / length;

    // Create offset
    float offset_x = normal_x * t / 2;
    float offset_y = normal_y * t / 2;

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

void gfx::render_line(renderer rnd, float x1, float y1, float x2, float y2, float t) {
    // Adjust for DPI
    x1 = px_actual(rnd, x1);
    y1 = px_actual(rnd, y1);
    x2 = px_actual(rnd, x2);
    y2 = px_actual(rnd, y2);
    t = px_actual(rnd, t);

    // Forward rendering
    render_line_raw(rnd, x1, y1, x2, y2, t);
}

void gfx::render_rect(renderer rnd, float x, float y, float w, float h, float t) {
    // Adjust for DPI
    x = px_actual(rnd, x);
    y = px_actual(rnd, y);
    w = px_actual(rnd, w);
    h = px_actual(rnd, h);
    t = px_actual(rnd, t);

    // Render top line
    SDL_FRect buffer = { x - t / 2, y - t / 2, w + t, t };
    SDL_FRect temp = buffer;
    SDL_RenderFillRect(rnd.base, &buffer);

    // Render left line
    buffer.w = t;
    buffer.h = h + t;
    SDL_RenderFillRect(rnd.base, &buffer);

    // Render right line
    buffer.x += w;
    SDL_RenderFillRect(rnd.base, &buffer);

    // Render bottom line
    temp.y += h;
    SDL_RenderFillRect(rnd.base, &temp);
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

void gfx::render_circle(gfx::renderer rnd, float cx, float cy, float r, float t) {
    assert(rnd.good());
    clear_buffer();

    // Fetch color from renderer
    SDL_FColor color = { };
    SDL_GetRenderDrawColorFloat(rnd.base, &color.r, &color.g, &color.b, &color.a);

    // Adjust for DPI
    cx = px_actual(rnd, cx);
    cy = px_actual(rnd, cy);
    r = px_actual(rnd, r);
    t = px_actual(rnd, t);

    // Compute vertices
    int segments = num_segments(r);
    float d_theta = 2 * std::numbers::pi / segments;
    float r1 = r + t / 2;
    float r2 = r - t / 2;
    for (int i = 0; i < segments + 1; i++) {
        float theta = i * d_theta;
        float cos = std::cosf(theta);
        float sin = std::sinf(theta);

        // Use outer and inner ring of vertices for triangle mesh
        SDL_FPoint outer = { cx + r1 * cos, cy + r1 * sin };
        SDL_FPoint inner = { cx + r2 * cos, cy + r2 * sin };
        vertex_buffer.emplace_back(outer, color);
        vertex_buffer.emplace_back(inner, color);
    }

    // Compute indices
    for (int i = 0; i < segments * 2; ++i) {
        index_buffer.push_back(i);
        index_buffer.push_back(i + 1);
        index_buffer.push_back(i + 2);
    }

    // Render
    render_buffer_geometry(rnd);
}

void gfx::render_fill_circle(renderer rnd, float cx, float cy, float r) {
    assert(rnd.good());
    clear_buffer();

    // Fetch color from renderer
    SDL_FColor color = { };
    SDL_GetRenderDrawColorFloat(rnd.base, &color.r, &color.g, &color.b, &color.a);

    // Adjust for DPI
    cx = px_actual(rnd, cx);
    cy = px_actual(rnd, cy);
    r = px_actual(rnd, r);

    // Compute vertices
    int segments = num_segments(r);
    float d_theta = 2 * std::numbers::pi / segments;
    for (int i = 0; i < segments + 1; i++) {
        float theta = i * d_theta;
        float cos = std::cosf(theta);
        float sin = std::sinf(theta);
        vertex_buffer.emplace_back(SDL_FPoint(cx + r * cos, cy + r * sin), color);
    }
    vertex_buffer.emplace_back(SDL_FPoint(cx, cy), color);

    // Compute indices
    for (int i = 0; i < segments; ++i) {
        index_buffer.push_back(vertex_buffer.size() - 1);
        index_buffer.push_back(i);
        index_buffer.push_back(i + 1);
    }

    // Render
    render_buffer_geometry(rnd);
}

void gfx::render_ellipse(renderer rnd, float cx, float cy, float a, float b,
                         float th, float t) {
    assert(rnd.good());
    clear_buffer();

    // Fetch color from renderer
    SDL_FColor color = { };
    SDL_GetRenderDrawColorFloat(rnd.base, &color.r, &color.g, &color.b, &color.a);

    // Adjust for DPI
    cx = px_actual(rnd, cx);
    cy = px_actual(rnd, cy);
    a = px_actual(rnd, a);
    b = px_actual(rnd, b);
    t = px_actual(rnd, t);

    // Compute vertices
    int segments = num_segments(a);
    float d_theta = 2 * std::numbers::pi / segments;
    float a1 = a + t / 2;
    float b1 = b + t / 2;
    float a2 = a - t / 2;
    float b2 = b - t / 2;
    for (int i = 0; i < segments + 1; i++) {
        float theta = i * d_theta;
        float cos = std::cosf(theta);
        float sin = std::sinf(theta);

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
    for (int i = 0; i < segments * 2; ++i) {
        index_buffer.push_back(i);
        index_buffer.push_back(i + 1);
        index_buffer.push_back(i + 2);
    }

    // Render
    render_buffer_geometry(rnd);
}
