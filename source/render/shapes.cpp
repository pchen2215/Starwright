#include "shapes.h"
#include "render.h"

constexpr int PX_PER_SEGMENT = 10;
constexpr int MIN_SEGMENTS = 3;
constexpr int MAX_SEGMENTS = 3000;

void render::draw_line(SDL_Renderer* renderer, const vec2& pt1, const vec2& pt2,
                       const color::rgba& color) {
    set_color(renderer, color);
    SDL_RenderLine(renderer, pt1.x, pt1.y, pt2.x, pt2.y);
}

void render::draw_circle(SDL_Renderer* renderer, const vec2& c, double r,
                         const color::rgba& fill) {
    if (fill == color::TRANSPARENT) { return; }

    // Decide number of triangles to draw
    int tris = ceil(2 * std::numbers::pi / asin(PX_PER_SEGMENT / (2 * r)));
    tris = std::clamp(tris, MIN_SEGMENTS, MAX_SEGMENTS);

    // Calculate triangles
    SDL_Vertex* pts = new SDL_Vertex[tris + 1];
    int* indices = new int[3 * tris];
    double angle_increment = 2 * std::numbers::pi / tris;
    for (int i = 0; i < tris; i++) {
        pts[i].position.x = c.x + r * cos(i * angle_increment);
        pts[i].position.y = c.y + r * sin(i * angle_increment);
        pts[i].color = { (float)fill.r, (float)fill.g, (float)fill.b, (float)fill.a };
        // Set triangle
        indices[i * 3] = tris;
        indices[i * 3 + 1] = i;
        indices[i * 3 + 2] = i + 1;
    }

    // Set final segment
    indices[tris * 3 - 1] = 0;
    pts[tris].position = { (float)c.x, (float)c.y };
    pts[tris].color = { (float)fill.r, (float)fill.g, (float)fill.b, (float)fill.a };

    // Draw circle
    SDL_RenderGeometry(renderer, nullptr, pts, tris + 1, indices, 3 * tris);
    delete[] pts;
    delete[] indices;

}

void render::draw_circle(SDL_Renderer* renderer, const vec2& c, double r,
                         const color::rgba& fill, const color::rgba& outline) {
    draw_circle(renderer, c, r, fill);
    set_color(renderer, outline);
    // Decide number of points to draw
    int num_pts = ceil(2 * std::numbers::pi / asin(PX_PER_SEGMENT / (2 * r)));
    num_pts = std::clamp(num_pts, MIN_SEGMENTS, MAX_SEGMENTS);

    // Find equidistant points along circle
    SDL_FPoint* pts = new SDL_FPoint[num_pts + 1];
    double angle_increment = 2 * std::numbers::pi / num_pts;
    for (int i = 0; i < num_pts; i++) {
        pts[i].x = c.x + r * cos(i * angle_increment);
        pts[i].y = c.y + r * sin(i * angle_increment);
    }
    pts[num_pts] = { (float)(c.x + r), (float)c.y };

    // Draw circle
    SDL_RenderLines(renderer, pts, num_pts + 1);
    delete[] pts;

}
