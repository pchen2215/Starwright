#pragma once

#include "color.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace ui::scoped {

    class style {
    public:

        style():
            _ccount(0), _vcount(0) { }

        ~style() { pop_all(); }

        void pop_all() {
            pop_all_colors();
            pop_all_vars();
        }

        void push_color(ImGuiCol idx, u8 r, u8 g, u8 b, u8 a) {
            ImGui::PushStyleColor(idx, to_imcol32(r, g, b, a));
            _ccount++;
        }

        void push_color(ImGuiCol idx, rgba col) {
            const auto [r, g, b, a] = col;
            push_color(idx, r, g, b, a);
        }

        void pop_colors(u32 count) {
            count = std::min(count, _ccount);
            ImGui::PopStyleColor(count);
            _ccount -= count;
        }

        void pop_all_colors() {
            pop_colors(_ccount);
        }

        void push_var(ImGuiStyleVar idx, f32 val) {
            ImGui::PushStyleVar(idx, val);
            _vcount++;
        }

        void push_var(ImGuiStyleVar idx, f32 x, f32 y) {
            ImGui::PushStyleVar(idx, { x, y });
            _vcount++;
        }

        void pop_vars(u32 count) {
            count = std::min(count, _vcount);
            ImGui::PopStyleVar(count);
            _vcount -= count;
        }

        void pop_all_vars() {
            pop_vars(_vcount);
        }

    private:

        u32 _ccount;
        u32 _vcount;

    };

}
