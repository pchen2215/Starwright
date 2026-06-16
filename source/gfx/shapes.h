#ifndef __GFX_SHAPES_H
#define __GFX_SHAPES_H

// =======================================================================================

#include "renderer.h"
#include "common/math/ellipse.h"
#include "common/math/rect.h"

namespace gfx {

// =======================================================================================
// LINE RENDERING
// =======================================================================================

    /// <summary>
    /// Renders a line.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="x1">The x-value of the first point in logical pixels.</param>
    /// <param name="y1">The y-value of the first point in logical pixels.</param>
    /// <param name="x2">The x-value of the second point in logical pixels.</param>
    /// <param name="y2">The y-value of the second point in logical pixels.</param>
    /// <param name="t">The thickness of the line in logical pixels.</param>
    void render_line(renderer rnd, f32 x1, f32 y1, f32 x2, f32 y2, f32 t);

    /// <summary>
    /// Renders a line.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="p1">The first point in logical pixels.</param>
    /// <param name="p2">The second point in logical pixels.</param>
    /// <param name="t">The thickness of the line in logical pixels.</param>
    inline void render_line(renderer rnd, const mat::vec2f p1, const mat::vec2f p2,
                            const f32 t) {
        render_line(rnd, p1.x, p1.y, p2.x, p2.y, t);
    }

// =======================================================================================
// TRIANGLE RENDERING
// =======================================================================================

    /// <summary>
    /// Renders a triangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="x1">The x-value of the first point in logical pixels.</param>
    /// <param name="y1">The y-value of the first point in logical pixels.</param>
    /// <param name="x2">The x-value of the second point in logical pixels.</param>
    /// <param name="y2">The y-value of the second point in logical pixels.</param>
    /// <param name="x3">The x-value of the third point in logical pixels.</param>
    /// <param name="y3">The y-value of the third point in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    void render_tri(renderer rnd, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 t);

    /// <summary>
    /// Renders a triangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="p1">The first point in logical pixels.</param>
    /// <param name="p2">The second point in logical pixels.</param>
    /// <param name="p3">The third point in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_tri(renderer rnd, const mat::vec2f p1, const mat::vec2f p2,
                           const mat::vec2f p3, const f32 t) {
        render_tri(rnd, p1.x, p1.y, p2.x, p2.y, p3.x, p3.y, t);
    }

    /// <summary>
    /// Renders a filled triangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="x1">The x-value of the first point in logical pixels.</param>
    /// <param name="y1">The y-value of the first point in logical pixels.</param>
    /// <param name="x2">The x-value of the second point in logical pixels.</param>
    /// <param name="y2">The y-value of the second point in logical pixels.</param>
    /// <param name="x3">The x-value of the third point in logical pixels.</param>
    /// <param name="y3">The y-value of the third point in logical pixels.</param>
    void render_fill_tri(renderer rnd, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3);

    /// <summary>
    /// Renders a filled triangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="p1">The first point in logical pixels.</param>
    /// <param name="p2">The second point in logical pixels.</param>
    /// <param name="p3">The third point in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_fill_tri(renderer rnd, const mat::vec2f p1, const mat::vec2f p2,
                                const mat::vec2f p3) {
        render_fill_tri(rnd, p1.x, p1.y, p2.x, p2.y, p3.x, p3.y);
    }

// =======================================================================================
// RECTANGLE RENDERING
// =======================================================================================

    /// <summary>
    /// Renders a rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="x">The x-value of the top-left corner in logical pixels.</param>
    /// <param name="y">The y-value of the top-left corner in logical pixels.</param>
    /// <param name="w">The width of the rectangle in logical pixels.</param>
    /// <param name="h">The height of the rectangle in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    void render_rect(renderer rnd, f32 x, f32 y, f32 w, f32 h, f32 t);

    /// <summary>
    /// Renders a rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="tl">The top-left corner in logical pixels.</param>
    /// <param name="br">The bottom-right corner in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_rect(renderer rnd, const mat::vec2f tl, const mat::vec2f br,
                            const f32 t) {
        assert(tl.x <= br.x && tl.y >= br.y);
        render_rect(rnd, tl.x, tl.y, br.x - tl.x, br.y - tl.y, t);
    }

    /// <summary>
    /// Renders a rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="rect">The rectangle with values in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_rect(renderer rnd, const mat::rectf rect, const f32 t) {
        const mat::vec2f tl = mat::rect_topleft(rect);
        const mat::vec2f br = mat::rect_botright(rect);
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
    void render_fill_rect(renderer rnd, f32 x, f32 y, f32 w, f32 h);

    /// <summary>
    /// Renders a filled rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="tl">The top-left corner in logical pixels.</param>
    /// <param name="br">The bottom-right corner in logical pixels.</param>
    inline void render_fill_rect(renderer rnd, const mat::vec2f tl, const mat::vec2f br) {
        assert(tl.x <= br.x && tl.y >= br.y);
        render_fill_rect(rnd, tl.x, tl.y, br.x - tl.x, br.y - tl.y);
    }

    /// <summary>
    /// Renders a filled rectangle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="rect">The rectangle with values in logical pixels.</param>
    inline void render_fill_rect(renderer rnd, const mat::rectf rect) {
        const mat::vec2f tl = mat::rect_topleft(rect);
        const mat::vec2f br = mat::rect_botright(rect);
        render_fill_rect(rnd, tl, br);
    }

// =======================================================================================
// ELLIPSE RENDERING
// =======================================================================================

    /// <summary>
    /// Renders a circle.
    /// </summary>
    /// <param name="rnd">The renderer.</param>
    /// <param name="cx">The x-value of the center in logical pixels.</param>
    /// <param name="cy">The y-value of the center in logical pixels.</param>
    /// <param name="r">The radius in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    void render_circle(renderer rnd, f32 cx, f32 cy, f32 r, f32 t);

    /// <summary>
    /// Renders a filled circle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="c">The center of the circle in logical pixels.</param>
    /// <param name="r">The radius of the circle in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_circle(renderer rnd, const mat::vec2f c, const f32 r,
                              const f32 t) {
        render_circle(rnd, c.x, c.y, r, t);
    }

    /// <summary>
    /// Renders a filled circle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="cx">The x-value of the center in logical pixels.</param>
    /// <param name="cy">The y-value of the center in logical pixels.</param>
    /// <param name="r">The radius in logical pixels.</param>
    void render_fill_circle(renderer rnd, f32 cx, f32 cy, f32 r);

    /// <summary>
    /// Renders a filled circle.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="c">The center of the circle in logical pixels.</param>
    /// <param name="r">The radius of the circle in logical pixels.</param>
    inline void render_fill_circle(renderer rnd, const mat::vec2f c, const f32 r) {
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
    void render_ellipse(renderer rnd, f32 cx, f32 cy, f32 a, f32 b, f32 th, f32 t);

    /// <summary>
    /// Renders an ellipse.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="c">The center of the ellipse in logical pixels.</param>
    /// <param name="a">The semi-major axis in logical pixels.</param>
    /// <param name="b">The semi-minor axis in logical pixels.</param>
    /// <param name="th">The angle of the semi major axis in radians.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_ellipse(renderer rnd, const mat::vec2f c, const f32 a, const f32 b,
                               const f32 th, const f32 t) {
        render_ellipse(rnd, c.x, c.y, a, b, th, t);
    }

    /// <summary>
    /// Renders an ellipse.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    /// <param name="e">The ellipse with values in logical pixels.</param>
    /// <param name="t">The thickness of the outline in logical pixels.</param>
    inline void render_ellipse(renderer rnd, ellipse e, f32 t) {
        mat::vec2f c = mat::vec2_cast<f32>(e.center);
        render_ellipse(rnd, c, e.semi_major, e.semi_minor, e.theta, t);
    }

}

// =======================================================================================
#endif
