#ifndef __GFX_SHAPES_H
#define __GFX_SHAPES_H

// Same-directory headers
#include "renderer.h"

// Other-directory headers
#include "common/math/vec2.h"
#include "utils/color.h"

// External headers
#include <SDL3/SDL.h>

namespace gfx {

    /// <summary>
    /// Renders a point.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="pt">The point to draw in logical pixels.</param>
    void render_point(renderer renderer, vec2 pt);

    void render_line(renderer renderer);

    /// <summary>
    /// Renders a rectangle.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="pt">The top-left point of the rectangle in logical pixels.</param>
    /// <param name="w">The width of the rectangle in logical pixels.</param>
    /// <param name="h">The height of the rectangle in logical pixels.</param>
    void render_rect(renderer renderer, vec2 pt, float w, float h);

    /// <summary>
    /// Renders a circle.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="c">The center of the circle in logical pixels.</param>
    /// <param name="r">The radius of the circle in logical pixels.</param>
    void render_circle(renderer renderer, vec2 c, float r);

}

#endif
