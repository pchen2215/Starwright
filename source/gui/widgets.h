#ifndef __GUI_WIDGETS_H
#define __GUI_WIDGETS_H

#include "map.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace gui {

// ================================================================================================
// gui::window_guard CLASS DEFINITION

    class window_guard {
    public: // ==========================================================================

        window_guard() = delete;
        ~window_guard() { ImGui::End(); }

        window_guard(const std::string& title, bool* open, const f32 x, const f32 y,
                     const f32 w, const f32 h);

    };

}

#endif
