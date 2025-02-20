#ifndef SHAPES_H
#define SHAPES_H

#include <SDL3/SDL.h>

/**
 * @brief Draws an unfilled circle on the current rendering target.
 * @param renderer The renderer which should draw the circle.
 * @param x0 The x coordinate of the circle center.
 * @param y0 The y coordinate of the circle center.
 * @param r The radius of the circle.
 */
void SDL_RenderCircleOutline(SDL_Renderer* renderer, float x0, float y0, float r);

/**
 * @brief Draws a filled circle on the current rendering target.
 * @param renderer The renderer which should draw the circle.
 * @param x0 The x coordinate of the circle center.
 * @param y0 The y coordinate of the circle center.
 * @param r The radius of the circle.
 */
void SDL_RenderCircleFill(SDL_Renderer* renderer, float x0, float y0, float r);

#endif
