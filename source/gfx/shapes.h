#ifndef __GFX_SHAPES_H
#define __GFX_SHAPES_H

// Lower-level headers
#include "renderer.h"

// Higher-level headers
#include "common/math/vec2.h"

namespace gfx {

    /// <summary>
    /// Renders a line.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="x1">The x-value of the first point in logical pixels.</param>
    /// <param name="y1">The y-value of the first point in logical pixels.</param>
    /// <param name="x2">The x-value of the second point in logical pixels.</param>
    /// <param name="y2">The y-value of the second point in logical pixels.</param>
    /// <param name="t">The thickness of the line in logical pixels.</param>
    void render_line(renderer renderer, float x1, float y1, float x2, float y2, float t);

    /// <summary>
    /// Renders a line.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="p1">The first point in logical pixels.</param>
    /// <param name="p2">The second point in logical pixels.</param>
    /// <param name="t">The thickness of the line in logical pixels.</param>
    inline void render_line(renderer renderer, vec2 p1, vec2 p2, float t) {
        render_line(renderer, p1.x, p1.y, p2.x, p2.y, t);
    }

    /// <summary>
    /// Renders a rectangle.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="x">The x-value of the top-left corner in logical pixels.</param>
    /// <param name="y">The y-value of the top-left corner in logical pixels.</param>
    /// <param name="w">The width of the rectangle in logical pixels.</param>
    /// <param name="h">The height of the rectangle in logical pixels.</param>
    /// <param name="t">The thickness of the rectangle outline in logical pixels.</param>
    void render_rect(renderer renderer, float x, float y, float w, float h, float t);

    /// <summary>
    /// Renders a rectangle.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="tl">The top-left corner in logical pixels.</param>
    /// <param name="br">The bottom-right corner in logical pixels.</param>
    /// <param name="t">The thickness of the rectangle outline in logical pixels.</param>
    inline void render_rect(renderer renderer, vec2 tl, vec2 br, float t) {
        assert(tl.x <= br.x && tl.y >= br.y);
        render_rect(renderer, tl.x, tl.y, br.x, br.y, t);
    }

    /// <summary>
    /// Renders a filled rectangle.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="x">The x-value of the top-left corner in logical pixels.</param>
    /// <param name="y">The y-value of the top-left corner in logical pixels.</param>
    /// <param name="w">The width of the rectangle in logical pixels.</param>
    /// <param name="h">The height of the rectangle in logical pixels.</param>
    void render_fill_rect(renderer renderer, float x, float y, float w, float h);

    /// <summary>
    /// Renders a filled rectangle.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="tl">The top-left corner in logical pixels.</param>
    /// <param name="br">The bottom-right corner in logical pixels.</param>
    inline void render_fill_rect(renderer renderer, vec2 tl, vec2 br) {
        assert(tl.x <= br.x && tl.y >= br.y);
        render_fill_rect(renderer, tl.x, tl.y, br.x, br.y);
    }

    /// <summary>
    /// Renders a circle.
    /// </summary>
    /// <param name="renderer">The renderer.</param>
    /// <param name="cx">The x-value of the center in logical pixels.</param>
    /// <param name="cy">The y-value of the center in logical pixels.</param>
    /// <param name="r">The radius in logical pixels.</param>
    void render_circle(renderer renderer, float cx, float cy, float r);

    /// <summary>
    /// Renders a filled circle.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="c">The center of the circle in logical pixels.</param>
    /// <param name="r">The radius of the circle in logical pixels.</param>
    inline void render_circle(renderer renderer, vec2 c, float r) {
        render_circle(renderer, c.x, c.y, r);
    }

    /// <summary>
    /// Renders a filled circle.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="cx">The x-value of the center in logical pixels.</param>
    /// <param name="cy">The y-value of the center in logical pixels.</param>
    /// <param name="r">The radius in logical pixels.</param>
    void render_fill_circle(renderer renderer, float cx, float cy, float r);

    /// <summary>
    /// Renders a filled circle.
    /// </summary>
    /// <param name="renderer">The renderer to use.</param>
    /// <param name="c">The center of the circle in logical pixels.</param>
    /// <param name="r">The radius of the circle in logical pixels.</param>
    inline void render_fill_circle(renderer renderer, vec2 c, float r) {
        render_fill_circle(renderer, c.x, c.y, r);
    }

}

#endif
