#ifndef __GUI_MAP_H
#define __GUI_MAP_H

#include "camera.h"
#include "simulation/core.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace gui {

    void draw_map(const sim::instance& sim, camera* cam, const f32 w, const f32 h);

}

#endif
