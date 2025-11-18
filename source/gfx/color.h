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

        // Type cast operator
        operator tgui::Color() const { return { r, g, b, a }; }
    };

}

#endif
