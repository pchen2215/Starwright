#include "render.h"
#include "gfx.h"
#include <SFML/Graphics.hpp>

extern GameWindow* WINDOW;

void gfx::fill_screen(color::rgba color) {
    sf::Color fill_color = { color.r, color.g, color.b, color.a };
    WINDOW->base().clear(fill_color);
}

void gfx::draw_line(const vec2& pt1, const vec2& pt2, double stroke, color::rgba color) {
    assert(false && "Function gfx::draw_line() not implemented");
}

void gfx::draw_rect(const vec2& pt, float width, float height, color::rgba fill_color,
                    float outline, color::rgba outline_color) {
    assert(false && "Function gfx::draw_rect() not implemented");
}

void gfx::draw_circle(const vec2& center, float radius, color::rgba fill_color,
                      float outline, color::rgba outline_color) {
    // Convert logical pixels to actual
    vec2 c = WINDOW->to_actual(center);
    radius = WINDOW->to_actual(radius);
    outline = WINDOW->to_actual(outline);

    // Make circle
    sf::CircleShape circle(radius);
    circle.setPosition({ (float)c.x, (float)c.y });
    circle.setFillColor({ fill_color.r, fill_color.g, fill_color.b, fill_color.a });
    circle.setPointCount(std::clamp((int)radius * 2, 8, 64));

    // Set circle outline if drawing outlined circle
    if (outline != 0.0) {
        circle.setOutlineThickness(outline);
        circle.setOutlineColor({ outline_color.r, outline_color.g, outline_color.b, outline_color.a });
    }

    // Draw circle
    WINDOW->base().draw(circle);
}
