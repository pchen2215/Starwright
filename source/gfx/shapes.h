#ifndef __GFX_SHAPES_H
#define __GFX_SHAPES_H

// Lower-level headers
#include "renderer.h"

// Higher-level headers
#include "common/math/ellipse.h"
#include "common/math/rect.h"
#include "common/math/vec2.h"

namespace gfx {

    /// <summary>
    /// Renders a line.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="x1">The x-value of the first point in logical pixels.</param>
    /// <param name="y1">The y-value of the first point in logical pixels.</param>
    /// <param name="x2">The x-value of the second point in logical pixels.</param>
    /// <param name="y2">The y-value of the second point in logical pixels.</param>
    /// <param name="t">The thickness of the line in logical pixels.</param>
    void render_line(renderer rnd, float x1, float y1, float x2, float y2, float t);

    /// <summary>
    /// Renders a line.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="p1">The first point in logical pixels.</param>
    /// <param name="p2">The second point in logical pixels.</param>
    /// <param name="t">The thickness of the line in logical pixels.</param>
    inline void render_line(renderer rnd, vec2 p1, vec2 p2, float t) {
        render_line(rnd, p1.x, p1.y, p2.x, p2.y, t);
    }

    /// <summary>
    /// Renders a rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="x">The x-value of the top-left corner in logical pixels.</param>
    /// <param name="y">The y-value of the top-left corner in logical pixels.</param>
    /// <param name="w">The width of the rectangle in logical pixels.</param>
    /// <param name="h">The height of the rectangle in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    void render_rect(renderer rnd, float x, float y, float w, float h, float t);

    /// <summary>
    /// Renders a rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="tl">The top-left corner in logical pixels.</param>
    /// <param name="br">The bottom-right corner in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_rect(renderer rnd, vec2 tl, vec2 br, float t) {
        assert(tl.x <= br.x && tl.y >= br.y);
        render_rect(rnd, tl.x, tl.y, br.x - tl.x, br.y - tl.y, t);
    }

    /// <summary>
    /// Renders a rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="rrect">The rectangle with values in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_rect(renderer rnd, rect rrect, float t) {
        vec2 tl = rrect.get_corner(rect::TL);
        vec2 br = rrect.get_corner(rect::BR);
        render_rect(rnd, tl, br, t);
    }

    /// <summary>
    /// Renders a filled rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="x">The x-value of the top-left corner in logical pixels.</param>
    /// <param name="y">The y-value of the top-left corner in logical pixels.</param>
    /// <param name="w">The width of the rectangle in logical pixels.</param>
    /// <param name="h">The height of the rectangle in logical pixels.</param>
    void render_fill_rect(renderer rnd, float x, float y, float w, float h);

    /// <summary>
    /// Renders a filled rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="tl">The top-left corner in logical pixels.</param>
    /// <param name="br">The bottom-right corner in logical pixels.</param>
    inline void render_fill_rect(renderer rnd, vec2 tl, vec2 br) {
        assert(tl.x <= br.x && tl.y >= br.y);
        render_fill_rect(rnd, tl.x, tl.y, br.x - tl.x, br.y - tl.y);
    }

    /// <summary>
    /// Renders a filled rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="rrect">The rectangle with values in logical pixels.</param>
    inline void render_fill_rect(renderer rnd, rect rrect) {
        vec2 tl = rrect.get_corner(rect::TL);
        vec2 br = rrect.get_corner(rect::BR);
        render_fill_rect(rnd, tl, br);
    }

    /// <summary>
    /// Renders a polygon.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="vertices">The vertices of the polygon in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    void render_poly(renderer rnd, const std::vector<vec2>& vertices, float t);

    /// <summary>
    /// Renders a filled polygon.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="vertices">The vertices of the polygon in logical pixels.</param>
    void render_fill_poly(renderer rnd, const std::vector<vec2>& vertices);

    /// <summary>
    /// Renders a circle.
    /// </summary>
    /// <param name="rnd">The renderer.</param>
    /// <param name="cx">The x-value of the center in logical pixels.</param>
    /// <param name="cy">The y-value of the center in logical pixels.</param>
    /// <param name="r">The radius in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    void render_circle(renderer rnd, float cx, float cy, float r, float t);

    /// <summary>
    /// Renders a filled circle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="c">The center of the circle in logical pixels.</param>
    /// <param name="r">The radius of the circle in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_circle(renderer rnd, vec2 c, float r, float t) {
        render_circle(rnd, c.x, c.y, r, t);
    }

    /// <summary>
    /// Renders a filled circle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="cx">The x-value of the center in logical pixels.</param>
    /// <param name="cy">The y-value of the center in logical pixels.</param>
    /// <param name="r">The radius in logical pixels.</param>
    void render_fill_circle(renderer rnd, float cx, float cy, float r);

    /// <summary>
    /// Renders a filled circle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="c">The center of the circle in logical pixels.</param>
    /// <param name="r">The radius of the circle in logical pixels.</param>
    inline void render_fill_circle(renderer rnd, vec2 c, float r) {
        render_fill_circle(rnd, c.x, c.y, r);
    }

    /// <summary>
    /// Renders an ellipse.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="cx">The x-value of the center in logical pixels.</param>
    /// <param name="cy">The y-value of the center in logical pixels.</param>
    /// <param name="a">The semi-major axis in logical pixels.</param>
    /// <param name="b">The semi-minor axis in logical pixels.</param>
    /// <param name="th">The angle of the semi major axis in radians.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    void render_ellipse(renderer rnd, float cx, float cy, float a, float b,
                        float th, float t);

    /// <summary>
    /// Renders an ellipse.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="c">The center of the ellipse in logical pixels.</param>
    /// <param name="a">The semi-major axis in logical pixels.</param>
    /// <param name="b">The semi-minor axis in logical pixels.</param>
    /// <param name="th">The angle of the semi major axis in radians.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_ellipse(renderer rnd, vec2 c, float a, float b,
                               float th, float t) {
        render_ellipse(rnd, c.x, c.y, a, b, th, t);
    }

    /// <summary>
    /// Renders an ellipse.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="e">The ellipse with values in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_ellipse(renderer rnd, ellipse e, float t) {
        render_ellipse(rnd, e.center, e.semi_major, e.semi_minor, e.theta, t);
    }

}

#endif
