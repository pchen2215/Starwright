#ifndef __GUI_H
#define __GUI_H

#include "style.h"
#include "widgets.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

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

// ================================================================================================
// UTILITY FUNCTIONS

    inline mat::vec2f get_mouse_relative_pos() {
        mat::vec2f pos = ImGui::GetMousePos();
        pos -= (mat::vec2f)ImGui::GetWindowPos();
        return pos;
    }

    // Returns where to place the next widget to center it, takes dimensions before DPI scaling
    inline mat::vec2f centered(mat::vec2f dim) {
        dim *= get_dpi();
        const mat::vec2f avail = ImGui::GetContentRegionAvail();
        return (avail - dim) * 0.5f;
    }

// ================================================================================================
// SHAPE DRAWING

    // Draws text, takes input relative to current window
    inline void draw_text(ImDrawList* list, const std::string& text, mat::vec2f pos,
                          gfx::rgba col) {
        const ImU32 color = IM_COL32(col.r, col.g, col.b, col.a);
        list->AddText((mat::vec2f)ImGui::GetWindowPos() + pos, color, text.data());
    }

    // Draws circle, takes input relative to current window before DPI scaling
    inline void draw_circle(ImDrawList* list, mat::vec2f c, f32 r, gfx::rgba col, f32 stroke) {
        r *= get_dpi();
        stroke *= get_dpi();
        const ImU32 color = IM_COL32(col.r, col.g, col.b, col.a);
        list->AddCircle((mat::vec2f)ImGui::GetWindowPos() + c, r, color, 0, stroke);
    }

    // Draws filled circle, takes input relative to current window before DPI scaling
    inline void draw_circle_filled(ImDrawList* list, mat::vec2f c, f32 r, gfx::rgba col) {
        r *= get_dpi();
        const ImU32 color = IM_COL32(col.r, col.g, col.b, col.a);
        list->AddCircleFilled((mat::vec2f)ImGui::GetWindowPos() + c, r, color);
    }

}

#endif
