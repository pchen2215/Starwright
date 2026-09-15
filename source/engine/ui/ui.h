#pragma once

#include "color.h"
#include "draw.h"
#include "metrics.h"
#include "style.h"
#include "widgets.h"
#include "window.h"

#include "app_state.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace ui {

// ================================================================================================

    void init(SDL_Window* win, SDL_Renderer* rnd);

    inline void deinit() {
        ImGui_ImplSDLRenderer3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
    }

// ================================================================================================
// CONFIGURATION

    void set_theme();
    void set_font(const std::string& ttf);

// ================================================================================================
// RUNTIME FUNCTIONALITY

    inline void handle_event(const SDL_Event& e) {
        ImGui_ImplSDL3_ProcessEvent(&e);
    }

    void begin_frame(const app_state& appst);

    inline void display(SDL_Renderer* rnd) {
        ImGui::Render();
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), rnd);
    }

// ================================================================================================

    // Returns mouse pos relative to OS window in render px
    inline mat::vec2f get_mouse_absolute_pos() {
        return ImGui::GetMousePos();
    }

    // Returns mouse pos relative to window in render px
    inline mat::vec2f get_mouse_relative_pos() {
        return ImGui::GetMousePos() - ImGui::GetWindowPos();
    }

    // Returns where to place the next widget to center it, takes dimensions in render px
    inline mat::vec2f centered(mat::vec2f dim) {
        return (ImGui::GetContentRegionAvail() - dim) * 0.5f;
    }

// ================================================================================================

}
