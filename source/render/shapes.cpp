#include "shapes.h"

// ================================================================================
// Circles/Ellipses

#define PX_PER_SEGMENT 10
#define MIN_SEGMENTS 5
#define MAX_SEGMENTS 5000
void gfx::render_circle_outline(SDL_Renderer* renderer, double x0, double y0, double r) {
    // Decide number of points to draw
    int num_pts = ceil(2 * std::numbers::pi / asin(PX_PER_SEGMENT / (2 * r)));
    num_pts = std::clamp(num_pts, MIN_SEGMENTS, MAX_SEGMENTS);

    // Find equidistant points along circle
    SDL_FPoint* pts = new SDL_FPoint[num_pts + 1];
    double angle_increment = 2 * std::numbers::pi / num_pts;
    for (int i = 0; i < num_pts; i++) {
        pts[i].x = x0 + r * cos(i * angle_increment);
        pts[i].y = y0 + r * sin(i * angle_increment);
    }
    pts[num_pts] = { (float)(x0 + r), (float)y0 };

    // Draw circle
    SDL_RenderLines(renderer, pts, num_pts + 1);
    delete[] pts;
}

void gfx::render_circle_outline(SDL_Renderer* renderer, const vec2& c, double r) {
    gfx::render_circle_outline(renderer, c.x, c.y, r);
}

void gfx::render_circle_fill(SDL_Renderer* renderer, double x0, double y0, double r) {
    // Decide number of triangles to draw
    int tris = ceil(2 * std::numbers::pi / asin(PX_PER_SEGMENT / (2 * r)));
    tris = std::clamp(tris, MIN_SEGMENTS, MAX_SEGMENTS);

    // Calculate triangles
    SDL_Vertex* pts = new SDL_Vertex[tris + 1];
    int* indices = new int[3 * tris];
    double angle_increment = 2 * std::numbers::pi / tris;
    for (int i = 0; i < tris; i++) {
        pts[i].position.x = x0 + r * cos(i * angle_increment);
        pts[i].position.y = y0 + r * sin(i * angle_increment);
        SDL_GetRenderDrawColorFloat(renderer, &pts[i].color.r, &pts[i].color.g,
                                    &pts[i].color.b, &pts[i].color.a);
        // Set triangle
        indices[i * 3] = tris;
        indices[i * 3 + 1] = i;
        indices[i * 3 + 2] = i + 1;
    }

    // Set final segment
    indices[tris * 3 - 1] = 0;
    pts[tris].position = { (float)x0, (float)y0 };
    SDL_GetRenderDrawColorFloat(renderer, &pts[tris].color.r, &pts[tris].color.g,
                                &pts[tris].color.b, &pts[tris].color.a);

    // Draw circle
    SDL_RenderGeometry(renderer, nullptr, pts, tris + 1, indices, 3 * tris);
    delete[] pts;
    delete[] indices;
}

void gfx::render_circle_fill(SDL_Renderer* renderer, const vec2& c, double r) {
    gfx::render_circle_fill(renderer, c.x, c.y, r);
}

void gfx::render_ellipse(SDL_Renderer* renderer, const ellipse& e) {
    // Decide number of points to draw
    int num_pts = ceil(2 * std::numbers::pi / asin(PX_PER_SEGMENT / (2 * e.semi_major)));
    num_pts = std::clamp(num_pts, MIN_SEGMENTS, MAX_SEGMENTS);

    // Find equidistant points along circle
    SDL_FPoint* pts = new SDL_FPoint[num_pts + 1];
    double angle_increment = 2 * std::numbers::pi / num_pts;
    for (int i = 0; i < num_pts; i++) {
        pts[i].x = e.semi_major * cos(i * angle_increment);
        pts[i].y = e.semi_minor * sin(i * angle_increment);
        pts[i] = { (float)(pts[i].x * cos(e.direction) - pts[i].y * sin(e.direction)),
                   (float)(pts[i].x * sin(e.direction) + pts[i].y * cos(e.direction)) };
        pts[i].x += e.center.x;
        pts[i].y += e.center.y;
    }
    pts[num_pts].x = e.semi_major;
    pts[num_pts].y = 0;
    pts[num_pts] = { (float)(pts[num_pts].x * cos(e.direction) - pts[num_pts].y * sin(e.direction)),
                     (float)(pts[num_pts].x * sin(e.direction) + pts[num_pts].y * cos(e.direction)) };
    pts[num_pts].x += e.center.x;
    pts[num_pts].y += e.center.y;

    // Draw circle
    SDL_RenderLines(renderer, pts, num_pts + 1);
    delete[] pts;
}

void gfx::render_ellipse_fill(SDL_Renderer* renderer, const ellipse& ellipse) {

}

// ==============================================================================================