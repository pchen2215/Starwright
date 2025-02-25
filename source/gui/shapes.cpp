#include "shapes.h"

// ================================================================================================
// Circles/Ellipses

#define PX_PER_SEGMENT 10
void SDL_RenderCircleOutline(SDL_Renderer* renderer, float x0, float y0, float r) {
    // Decide number of tris to draw
    int num_triangles = ceil(2 * std::numbers::pi / asin(PX_PER_SEGMENT / (2 * r)));
    num_triangles = std::clamp(num_triangles, 16, 144);

    // Prepare to draw
    SDL_Vertex vertices[3];
    vertices[0].position = vertices[1].position = vertices[2].position = { x0, y0 };
    vertices[1].position.x += r;

    // Draw circle
    float current_angle = 0.0f;
    for (int i = 0; i < num_triangles; i++) {
        // Calculate vertex
        int v = i % 2;
        current_angle += 2 * std::numbers::pi / num_triangles;
        vertices[v].position.x = x0 + r * cos(current_angle);
        vertices[v].position.y = y0 + r * sin(current_angle);
        // Draw line segment
        SDL_RenderLine(renderer, vertices[0].position.x, vertices[0].position.y,
                       vertices[1].position.x, vertices[1].position.y);
    }
}

void SDL_RenderCircleFill(SDL_Renderer* renderer, float x0, float y0, float r) {
    // Set draw color
    SDL_FColor rcolor;
    SDL_GetRenderDrawColorFloat(renderer, &rcolor.r, &rcolor.g, &rcolor.b, &rcolor.a);

    // Decide number of tris to draw
    int num_triangles = ceil(2 * std::numbers::pi / asin(PX_PER_SEGMENT / (2 * r)));
    num_triangles = std::clamp(num_triangles, 16, 144);

    // Prepare to draw triangles
    SDL_Vertex vertices[3];
    vertices[0].position = vertices[1].position = vertices[2].position = { x0, y0 };
    vertices[1].position.x += r;
    vertices[0].color = vertices[1].color = vertices[2].color
        = { rcolor.r, rcolor.g, rcolor.b, rcolor.a };

    // Draw circle
    float current_angle = 0.0f;
    for (int i = 0; i < num_triangles; i++) {
        // Calculate vertex
        int v = i % 2;
        current_angle += 2 * std::numbers::pi / num_triangles;
        vertices[v].position.x = x0 + r * cos(current_angle);
        vertices[v].position.y = y0 + r * sin(current_angle);
        // Draw triangle
        SDL_RenderGeometry(renderer, nullptr, vertices, 3, nullptr, 0);
    }
}

// ================================================================================================
