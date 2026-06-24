#ifndef __GUI_H
#define __GUI_H

#include "style.h"
#include "widgets.h"
#include "gfx/gfx.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <misc/freetype/imgui_freetype.h>

namespace gui {

// ================================================================================================
// INITIALIZATION

    void init(SDL_Window* win, SDL_Renderer* rnd);
    void deinit();

    void set_theme();

// ================================================================================================
// CONFIGURATION

    f32 get_dpi();
    void set_dpi(const f32 val);

    void set_font(const std::string& ttf);

// ================================================================================================
// RUNTIME OPERATIONS

    inline void handle_event(const SDL_Event& e) {
        ImGui_ImplSDL3_ProcessEvent(&e);
    }

    inline void begin_frame(SDL_Window* win) {
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
    }

    inline void display(SDL_Renderer* rnd) {
        ImGui::Render();
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), rnd);
    }

}

#endif
