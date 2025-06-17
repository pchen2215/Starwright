#include "shapes.h"

/// <summary>
/// Makes a SFML rectangle for rendering.
/// </summary>
/// <param name="pt">The position of the rectangle.</param>
/// <param name="w">The width of the rectangle.</param>
/// <param name="h">The height of the rectangle.</param>
/// <param name="fill">The fill color of the rectangle.</param>
/// <returns>The rectangle object.</returns>
static sf::RectangleShape make_rect(const vec2& pt, float w, float h, color::rgba fill) {
    sf::RectangleShape rect({ w, h });
    rect.setPosition({ (float)pt.x, (float)pt.y });
    rect.setFillColor({ fill.r, fill.g, fill.b, fill.a });
    return rect;
}

/// <summary>
/// Makes a SFML circle for rendering.
/// </summary>
/// <param name="c">The center of the circle.</param>
/// <param name="r">The radius of the circle.</param>
/// <param name="fill">The fill color of the circle.</param>
/// <returns>The circle object.</returns>
static sf::CircleShape make_circle(const vec2& c, float r, color::rgba fill) {
    sf::CircleShape circle(r);
    circle.setPosition({ (float)c.x, (float)c.y });
    circle.setFillColor({ fill.r, fill.g, fill.b, fill.a });
    circle.setPointCount(std::clamp((int)r * 2, 8, 64));
    return circle;
}

void render::draw_rect(sf::RenderWindow& window, const vec2& pt, float w, float h,
                       color::rgba fill) {
    window.draw(make_rect(pt, w, h, fill));
}

void render::draw_rect(sf::RenderWindow& window, const vec2& pt, float w, float h,
                       color::rgba fill, float stroke, color::rgba outline) {
    if (stroke == 0 || outline.a == 0) {
        draw_rect(window, pt, w, h, fill);
    } else {
        sf::RectangleShape rect = make_rect(pt, w, h, fill);
        rect.setOutlineThickness(stroke);
        rect.setOutlineColor({ outline.r, outline.g, outline.b, outline.a });
        window.draw(rect);
    }
}

void render::draw_circle(sf::RenderWindow& window, const vec2& c, float r,
                         color::rgba fill) {
    window.draw(make_circle(c, r, fill));
}

void render::draw_circle(sf::RenderWindow& window, const vec2& c, float r,
                         color::rgba fill, float stroke, color::rgba outline) {
    if (stroke == 0 || outline.a == 0) {
        draw_circle(window, c, r, fill);
    } else {
        sf::CircleShape circle = make_circle(c, r, fill);
        circle.setOutlineThickness(stroke);
        circle.setOutlineColor({ outline.r, outline.g, outline.b, outline.a });
        window.draw(circle);
    }
}
