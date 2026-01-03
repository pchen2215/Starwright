#ifndef __GFX_COLOR_H
#define __GFX_COLOR_H

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gfx {

    struct rgba {
        uint8 r = 0;
        uint8 g = 0;
        uint8 b = 0;
        uint8 a = 0;

        /// <summary>
        /// Converts a color to string representation.
        /// </summary>
        /// <returns>The string representation of the color in the form
        /// "(r, g, b, a)".</returns>
        std::string to_string() const {
            std::string red = std::to_string(r);
            std::string green = std::to_string(g);
            std::string blue = std::to_string(b);
            std::string alpha = std::to_string(a);
            return "(" + red + ", " + green + ", " + blue + ", " + alpha + ")";
        }

        // Type cast operator
        constexpr operator tgui::Color() const { return { r, g, b, a }; }

        // Comparison operators
        constexpr bool operator==(const rgba& other) const = default;
        constexpr bool operator!=(const rgba& other) const = default;
    };

}

#endif
