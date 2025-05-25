#ifndef __SHAPES_H
#define __SHAPES_H

#include "utils/ellipse.h"
#include "utils/vec2.h"
#include <SDL3/SDL.h>

namespace gfx {

    /// <summary>
    /// Draws an unfilled circle.
    /// </summary>
    /// <param name="renderer">The rendering context.</param>
    /// <param name="x0">The circle center x.</param>
    /// <param name="y0">The circle center y.</param>
    /// <param name="r">The radius of the circle.</param>
    void render_circle_outline(SDL_Renderer* renderer, double x0, double y0,
                               double r);

    /// <summary>
    /// Draws an unfilled circle.
    /// </summary>
    /// <param name="renderer">The rendering context.</param>
    /// <param name="c">The circle center.</param>
    /// <param name="r">The radius of the circle.</param>
    void render_circle_outline(SDL_Renderer* renderer, const vec2& c, double r);

    /// <summary>
    /// Draws a filled circle.
    /// </summary>
    /// <param name="renderer">The rendering context.</param>
    /// <param name="x0">The circle center x.</param>
    /// <param name="y0">The circle center y.</param>
    /// <param name="r">The radius of the circle.</param>
    void render_circle_fill(SDL_Renderer* renderer, double x0, double y0,
                            double r);

    /// <summary>
    /// Draws a filled circle.
    /// </summary>
    /// <param name="renderer">The rendering context.</param>
    /// <param name="c">The circle center.</param>
    /// <param name="r">The radius of the circle.</param>
    void render_circle_fill(SDL_Renderer* renderer, const vec2& c, double r);

    /// <summary>
    /// Draws an unfilled ellipse.
    /// </summary>
    /// <param name="renderer">The rendering context.</param>
    /// <param name="e">The ellipse to draw.</param>
    void render_ellipse(SDL_Renderer* renderer, const ellipse& e);

    /// <summary>
    /// Draws a filled ellipse.
    /// </summary>
    /// <param name="renderer">The rendering context.</param>
    /// <param name="e">The ellipse to draw.</param>
    void render_ellipse_fill(SDL_Renderer* renderer, const ellipse& e);

} // namespace gfx

#endif
