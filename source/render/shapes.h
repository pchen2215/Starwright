#ifndef __SHAPES_H
#define __SHAPES_H

#include "utils/color.h"
#include "utils/spatial/vec2.h"
#include <SDL3/SDL.h>

namespace render {

    /// <summary>
    /// Draws a line between two points.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="pt1">The first point.</param>
    /// <param name="pt2">The second point.</param>
    /// <param name="color">The color of the line.</param>
    void draw_line(SDL_Renderer* renderer, const vec2& pt1, const vec2& pt2,
                   const color::rgba& color);

    /// <summary>
    /// Draws a circle.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="c">The center of the circle.</param>
    /// <param name="r">The radius of the circle.</param>
    /// <param name="fill">The fill color of the circle.</param>
    void draw_circle(SDL_Renderer* renderer, const vec2& c, double r,
                     const color::rgba& fill);

    /// <summary>
    /// Draws a circle.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="c">The center of the circle.</param>
    /// <param name="r">The radius of the circle.</param>
    /// <param name="fill">The fill color of the circle.</param>
    /// <param name="outline">The outline color of the circle.</param>
    void draw_circle(SDL_Renderer* renderer, const vec2& c, double r,
                     const color::rgba& fill, const color::rgba& outline);

}

#endif
