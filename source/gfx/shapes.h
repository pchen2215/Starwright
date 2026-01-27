#ifndef __GFX_SHAPES_H
#define __GFX_SHAPES_H

#include "renderer.h"
#include "common/math/ellipse.h"
#include <arclib/rect.h>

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
    inline void render_line(renderer rnd, arcl::vec2f p1, arcl::vec2f p2, float t) {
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
    inline void render_rect(renderer rnd, arcl::vec2f tl, arcl::vec2f br, float t) {
        assert(tl.x <= br.x && tl.y >= br.y);
        render_rect(rnd, tl.x, tl.y, br.x - tl.x, br.y - tl.y, t);
    }

    /// <summary>
    /// Renders a rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="rrect">The rectangle with values in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_rect(renderer rnd, arcl::rectf rrect, float t) {
        arcl::vec2f tl = arcl::rect_topleft(rrect);
        arcl::vec2f br = arcl::rect_botright(rrect);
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
    inline void render_fill_rect(renderer rnd, arcl::vec2f tl, arcl::vec2f br) {
        assert(tl.x <= br.x && tl.y >= br.y);
        render_fill_rect(rnd, tl.x, tl.y, br.x - tl.x, br.y - tl.y);
    }

    /// <summary>
    /// Renders a filled rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="rrect">The rectangle with values in logical pixels.</param>
    inline void render_fill_rect(renderer rnd, arcl::rectf rrect) {
        arcl::vec2f tl = arcl::rect_topleft(rrect);
        arcl::vec2f br = arcl::rect_botright(rrect);
        render_fill_rect(rnd, tl, br);
    }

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
    inline void render_circle(renderer rnd, arcl::vec2f c, float r, float t) {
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
    inline void render_fill_circle(renderer rnd, arcl::vec2f c, float r) {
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
    inline void render_ellipse(renderer rnd, arcl::vec2f c, float a, float b,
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
        arcl::vec2f c = arcl::vec2_cast<float>(e.center);
        render_ellipse(rnd, c, e.semi_major, e.semi_minor, e.theta, t);
    }

}

#endif
