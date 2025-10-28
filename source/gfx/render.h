#ifndef __GFX_RENDER_H
#define __GFX_RENDER_H

// Other-directory headers
#include "common/math/vec2.h"
#include "utils/color.h"

namespace gfx {

    /// <summary>
    /// Clears and fills the screen with a color.
    /// </summary>
    /// <param name="color">The color used to fill the screen.</param>
    void fill_screen(color::rgba color);

    /// <summary>
    /// Draws a line between two points.
    /// </summary>
    /// <param name="pt1">The first point.</param>
    /// <param name="pt2">The second point.</param>
    /// <param name="stroke">The pixel width of the line.</param>
    /// <param name="color">The color of the line.</param>
    void draw_line(const vec2& pt1, const vec2& pt2, double stroke, color::rgba color);

    /// <summary>
    /// Draws a rectangle.
    /// </summary>
    /// <param name="pt">The top-left corner.</param>
    /// <param name="width">The width of the rectangle.</param>
    /// <param name="height">The height of the rectangle.</param>
    /// <param name="fill_color">The fill color of the rectangle.</param>
    /// <param name="outline">The outline width of the rectangle.</param>
    /// <param name="outline_color">The outline color of the rectangle.</param>
    void draw_rect(const vec2& pt, float width, float height, color::rgba fill_color,
                   float outline = 0, color::rgba outline_color = color::TRANSPARENT);

    /// <summary>
    /// Draws a circle.
    /// </summary>
    /// <param name="center">The center of the circle.</param>
    /// <param name="radius">The radius of the circle.</param>
    /// <param name="fill_color">The fill color of the circle.</param>
    /// <param name="outline">The outline width of the circle.</param>
    /// <param name="outline_color">The outline color of the circle.</param>
    void draw_circle(const vec2& center, float radius, color::rgba fill_color,
                     float outline = 0, color::rgba outline_color = color::TRANSPARENT);

}

#endif
