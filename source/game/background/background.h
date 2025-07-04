#ifndef __GAME_BACKGROUND_H
#define __GAME_BACKGROUND_H

#include "utils/color.h"
#include "utils/spatial/vec2.h"

namespace game {

    constexpr int BG_LAYERS = 4;
    constexpr float BG_DEFAULT_DENSITY = 0.05;
    constexpr color::rgba BG_DEFAULT_COLOR = { 10, 10, 10, 255 };

    struct background {
        std::array<std::vector<vec2>, BG_LAYERS> stars;
        color::rgba color = BG_DEFAULT_COLOR;
        float density = BG_DEFAULT_DENSITY;
    };

    /// <summary>
    /// Generates a background of stars.
    /// </summary>
    /// <param name="bg">The background to generate.</param>
    /// <param name="width">The background width in screen pixels.</param>
    /// <param name="height">The background height in screen pixels.</param>
    void generate_background(background& bg, int width, int height);

}

#endif
