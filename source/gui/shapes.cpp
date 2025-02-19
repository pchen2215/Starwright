#include "shapes.h"

#define PX_PER_CIRCLE_SEGMENT 10

void SDL_RenderCircleOutline(SDL_Renderer* renderer, float center_x, float center_y, float radius) {
    // Decide number of triangles to draw
    #define PX_PER_LINE_SEGMENT 10
    int num_triangles = ceil(2 * std::numbers::pi / asin(PX_PER_LINE_SEGMENT / (2 * radius)));
    num_triangles = std::clamp(num_triangles, 16, 144);

    // Prepare to draw triangles
    SDL_Vertex vertices[3];
    vertices[0].position = vertices[1].position = vertices[2].position = { center_x, center_y };
    vertices[1].position.x += radius;

    // Draw triangles
    float current_angle = 0.0f;
    for (int i = 0; i < num_triangles; i++) {
        // Calculate vertex
        int v = i % 2;
        current_angle += 2 * std::numbers::pi / num_triangles;
        vertices[v].position.x = center_x + radius * cos(current_angle);
        vertices[v].position.y = center_y + radius * sin(current_angle);
        SDL_RenderLine(renderer, vertices[0].position.x, vertices[0].position.y,
                       vertices[1].position.x, vertices[1].position.y);
    }
}
void SDL_RenderCircleFill(SDL_Renderer* renderer, float center_x, float center_y, float radius) {
    // Set draw color
    SDL_FColor rcolor;
    SDL_GetRenderDrawColorFloat(renderer, &rcolor.r, &rcolor.g, &rcolor.b, &rcolor.a);

    // Decide number of triangles to draw
    int num_triangles = ceil(2 * std::numbers::pi / asin(PX_PER_LINE_SEGMENT / (2 * radius)));
    num_triangles = std::clamp(num_triangles, 16, 144);

    // Prepare to draw triangles
    SDL_Vertex vertices[3];
    vertices[0].position = vertices[1].position = vertices[2].position = { center_x, center_y };
    vertices[1].position.x += radius;
    vertices[0].color = vertices[1].color = vertices[2].color
        = { rcolor.r, rcolor.g, rcolor.b, rcolor.a };

    // Draw triangles
    float current_angle = 0.0f;
    for (int i = 0; i < num_triangles; i++) {
        // Calculate vertex
        int v = i % 2;
        current_angle += 2 * std::numbers::pi / num_triangles;
        vertices[v].position.x = center_x + radius * cos(current_angle);
        vertices[v].position.y = center_y + radius * sin(current_angle);
        SDL_RenderGeometry(renderer, nullptr, vertices, 3, nullptr, 0);
    }
}