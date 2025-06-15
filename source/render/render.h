#ifndef __RENDER_H
#define __RENDER_H

#include "utils/color.h"
#include <SDL3/SDL.h>

namespace render {

    /// <summary>
    /// Sets the color for a renderer.
    /// </summary>
    /// <param name="r">The renderer.</param>
    /// <param name="red">The red-value of the color.</param>
    /// <param name="green">The green-value of the color.</param>
    /// <param name="blue">The blue-value of the color.</param>
    /// <param name="alpha">The alpha-value of the color.</param>
    void set_color(SDL_Renderer* r, uint8_t red, uint8_t green,
                   uint8_t blue, uint8_t alpha);

    /// <summary>
    /// Sets the color for a renderer.
    /// </summary>
    /// <param name="r">The renderer.</param>
    /// <param name="color">The color.</param>
    void set_color(SDL_Renderer* r, color::rgba color);



}

#endif
