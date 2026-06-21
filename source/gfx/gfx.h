#ifndef __GFX_H
#define __GFX_H

#include "color.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

namespace gfx {

// ================================================================================================
// INITIALIZATION

    inline void init() {
        SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO);
        TTF_Init();
    }

    inline void deinit() {
        TTF_Quit();
        SDL_Quit();
    }

}

#endif
