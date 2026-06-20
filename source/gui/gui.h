#ifndef __GUI_H
#define __GUI_H

#include "gfx/gfx.h"
#include <SDL3/SDL.h>

namespace gui {

    void init(SDL_Window* win, gfx::renderer rnd);

    void deinit();

    void handle_event(const SDL_Event& e);

    void begin_frame(SDL_Window* win);

    void display(gfx::renderer rnd);

}

#endif
