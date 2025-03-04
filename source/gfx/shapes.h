#ifndef SHAPES_H
#define SHAPES_H

#include <SDL3/SDL.h>
#include "../utils/vec2.h"
#include "../utils/ellipse.h"

class Ellipse;
namespace gfx { // ================================================================================

    /**
     * @brief Draws an unfilled circle on the current rendering target.
     * @param renderer The renderer which should draw the circle.
     * @param x0 The x coordinate of the circle center.
     * @param y0 The y coordinate of the circle center.
     * @param r The radius of the circle.
     */
    void render_circle_outline(SDL_Renderer* renderer, float x0, float y0, float r);

    /**
     * @brief Draws an unfilled circle on the current rendering target.
     * @param renderer The renderer which should draw the circle.
     * @param c The center of the circle.
     * @param r The radius of the circle.
     */
    void render_circle_outline(SDL_Renderer* renderer, const Vec2& c, float r);

    /**
     * @brief Draws a filled circle on the current rendering target.
     * @param renderer The renderer which should draw the circle.
     * @param x0 The x coordinate of the circle center.
     * @param y0 The y coordinate of the circle center.
     * @param r The radius of the circle.
     */
    void render_circle_fill(SDL_Renderer* renderer, float x0, float y0, float r);

    /**
     * @brief Draws a filled circle on the current rendering target.
     * @param renderer The renderer which should draw the circle.
     * @param c The center of the circle.
     * @param r The radius of the circle.
     */
    void render_circle_fill(SDL_Renderer* renderer, const Vec2& c, float r);

    /**
     * @brief Draws an unfilled ellipse on the current rendering target.
     * @param renderer The renderer which should draw the circle.
     * @param ellipse The ellipse to draw.
     */
    void render_ellipse(SDL_Renderer* renderer, const Ellipse& e);

    /**
     * @brief Draws a filled ellipse on the current rendering target.
     * @param renderer The renderer which should draw the circle.
     * @param ellipse The ellipse to draw.
     */
    void render_ellipse_fill(SDL_Renderer* renderer, const Ellipse& ellipse);

} // ==============================================================================================

#endif
