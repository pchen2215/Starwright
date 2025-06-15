#ifndef __GAME_BACKGROUND_H
#define __GAME_BACKGROUND_H

#include "utils/color.h"
#include "utils/spatial/vec2.h"
#include <SDL3/SDL.h>

namespace game {

    constexpr int BG_LAYERS = 4;
    constexpr double BG_DEFAULT_DENSITY = 0.75;
    constexpr color::rgba BG_DEFAULT_COLOR = { 10, 10, 10, 255 };

    struct background {
        std::array<std::vector<vec2>, BG_LAYERS> stars;
        color::rgba color = BG_DEFAULT_COLOR;
    };

    /// <summary>
    /// Generates a background of stars.
    /// </summary>
    /// <param name="width">The background width in screen pixels.</param>
    /// <param name="height">The background height in screen pixels.</param>
    /// <param name="density">The density of stars in the background, as a decimal
    /// value in the range [0.0, 1.0]. A lower value will result in fewer stars
    /// generated, and a higher value will result in more.</param>
    /// <param name="color">The color of the background in RGBA.</param>
    /// <returns>The background.</returns>
    background generate_background(int width, int height, double density,
                                   const color::rgba& color);

}

#endif
