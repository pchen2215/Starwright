#ifndef __SHAPES_H
#define __SHAPES_H

#include "utils/spatial/vec2.h"
#include "utils/ellipse.h"
#include <SDL3/SDL.h>

namespace gfx {

    /// <summary>
    /// Draws an unfilled circle.
    /// </summary>
    /// <param name="renderer">The renderer which should draw the circle.</param>
    /// <param name="x0">The x coordinate of the circle center.</param>
    /// <param name="y0">The y coordinate of the circle center.</param>
    /// <param name="r">The radius of the circle.</param>
    void render_circle_outline(SDL_Renderer* renderer, double x0, double y0, double r);

    /// <summary>
    /// Draws an unfilled circle.
    /// </summary>
    /// <param name="renderer">The renderer which should draw the circle.</param>
    /// <param name="c">A vec2 representing the center of the circle.</param>
    /// <param name="r">The radius of the circle.</param>
    void render_circle_outline(SDL_Renderer* renderer, const vec2& c, double r);

    /// <summary>
    /// Draws a filled circle.
    /// </summary>
    /// <param name="renderer">The renderer which should draw the circle.</param>
    /// <param name="x0">The x coordinate of the circle center.</param>
    /// <param name="y0">The y coordinate of the circle center.</param>
    /// <param name="r">The radius of the circle.</param>
    void render_circle_fill(SDL_Renderer* renderer, double x0, double y0, double r);

    /// <summary>
    /// Draws a filled circle.
    /// </summary>
    /// <param name="renderer">The renderer which should draw the circle.</param>
    /// <param name="c">A vec2 representing the center of the circle.</param>
    /// <param name="r">The radius of the circle.</param>
    void render_circle_fill(SDL_Renderer* renderer, const vec2& c, double r);

    /// <summary>
    /// Draws an unfilled ellipse.
    /// </summary>
    /// <param name="renderer">The renderer which should draw the ellipse.</param>
    /// <param name="e">The ellipse to draw.</param>
    void render_ellipse(SDL_Renderer* renderer, const ellipse& e);

    /// <summary>
    /// Draws a filled ellipse.
    /// </summary>
    /// <param name="renderer">The renderer which should draw the ellipse.</param>
    /// <param name="e">The ellipse to draw.</param>
    void render_ellipse_fill(SDL_Renderer* renderer, const ellipse& e);

}

#endif
