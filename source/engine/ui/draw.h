#pragma once

#include "color.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace ui {

    // Takes all values in window-relative render pixels 
    inline void draw_text(ImDrawList* list, const std::string& text, mat::vec2f pos,
                          rgba col) {
        list->AddText(ImGui::GetWindowPos() + pos, to_imcol32(col), text.data());
    }

    // Takes all values in window-relative render pixels 
    inline void draw_circle(ImDrawList* list, mat::vec2f c, f32 r, rgba col, f32 stroke) {
        list->AddCircle(ImGui::GetWindowPos() + c, r, to_imcol32(col), 0, stroke);
    }

    // Takes all values in window-relative render pixels 
    inline void draw_circle_filled(ImDrawList* list, mat::vec2f c, f32 r, rgba col) {
        list->AddCircleFilled(ImGui::GetWindowPos() + c, r, to_imcol32(col));
    }

    // Takes all values in window-relative render pixels
    inline void draw_polyline(ImDrawList* list, const std::vector<mat::vec2f>& vertices,
                              rgba col, f32 stroke, bool closed) {
        static std::vector<ImVec2> buf;
        buf.clear();
        for (mat::vec2f pt: vertices) {
            buf.push_back(ImGui::GetWindowPos() + pt);
        }

        const ImU32 color = to_imcol32(col);
        if (closed) {
            list->AddPolyline(buf.data(), buf.size(), color, stroke, ImDrawFlags_Closed);
        } else list->AddPolyline(buf.data(), buf.size(), color, stroke);
    }

}
