#ifndef __SHAPES_H
#define __SHAPES_H

#include "utils/color.h"
#include "utils/spatial/vec2.h"
#include <SFML/Graphics.hpp>

namespace render {

    /// <summary>
    /// Draws a line between two points.
    /// </summary>
    /// <param name="window">The window to draw to.</param>
    /// <param name="pt1">The first point.</param>
    /// <param name="pt2">The second point.</param>
    /// <param name="color">The color of the line.</param>
    void draw_line(sf::RenderWindow& window, const vec2& pt1, const vec2& pt2,
                   color::rgba color);

    /// <summary>
    /// Draws a rectangle.
    /// </summary>
    /// <param name="window">The window to draw to.</param>
    /// <param name="pt">The top-left corner of the rectangle.</param>
    /// <param name="w">The width of the rectangle.</param>
    /// <param name="h">The height of the rectangle.</param>
    /// <param name="fill">The fill color of the rectangle.</param>
    void draw_rect(sf::RenderWindow& window, const vec2& pt, float w, float h,
                   color::rgba fill);

    /// <summary>
    /// Draws a rectangle.
    /// </summary>
    /// <param name="window">The window to draw to.</param>
    /// <param name="pt">The position of the rectangle.</param>
    /// <param name="w">The width of the rectangle.</param>
    /// <param name="h">The height of the rectangle.</param>
    /// <param name="fill">The fill color of the rectangle.</param>
    /// <param name="stroke">The stroke thickness of the rectangle.</param>
    /// <param name="outline">The outline color of the rectangle.</param>
    void draw_rect(sf::RenderWindow& window, const vec2& pt, float w, float h,
                   color::rgba fill, float stroke, color::rgba outline);

    /// <summary>
    /// Draws a circle.
    /// </summary>
    /// <param name="window">The window to draw to.</param>
    /// <param name="c">The center of the circle.</param>
    /// <param name="r">The radius of the circle.</param>
    /// <param name="fill">The fill color of the circle.</param>
    void draw_circle(sf::RenderWindow& window, const vec2& c, float r,
                     color::rgba fill);

    /// <summary>
    /// Draws a circle.
    /// </summary>
    /// <param name="window">The window to draw to.</param>
    /// <param name="c">The center of the circle.</param>
    /// <param name="r">The radius of the circle.</param>
    /// <param name="fill">The fill color of the circle.</param>
    /// <param name="stroke">The stroke thickness of the circle.</param>
    /// <param name="outline">The outline color of the circle.</param>
    void draw_circle(sf::RenderWindow& window, const vec2& c, float r,
                     color::rgba fill, float stroke, color::rgba outline);

}

#endif
