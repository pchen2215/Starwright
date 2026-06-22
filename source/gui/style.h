#ifndef __GUI_STYLE_H
#define __GUI_STYLE_H

#include "gfx/color.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace gui::scoped {

    class style {
    public: // ==========================================================================

        style():
            _ccount(0), _vcount(0) { }

        ~style() {
            pop_color(_ccount);
            pop_var(_vcount);
        }

        // ==============================================================================

        void push_color(const ImGuiCol idx, const f32 r, const f32 g, const f32 b,
                        const f32 a) {
            ImGui::PushStyleColor(idx, { r, g, b, a });
            _ccount++;
        }

        void push_color(const ImGuiCol idx, const gfx::rgba col) {
            push_color(idx, col.r, col.g, col.b, col.a);
        }

        void pop_color(const u32 count) {
            ImGui::PopStyleColor(count);
        }

        // ==============================================================================

        void push_var(const ImGuiStyleVar idx, const f32 val) {
            ImGui::PushStyleVar(idx, val);
            _vcount++;
        }

        void push_var(const ImGuiStyleVar idx, const f32 x, const f32 y) {
            ImGui::PushStyleVar(idx, { x, y });
            _vcount++;
        }

        void pop_var(const u32 count) {
            ImGui::PopStyleVar(count);
        }

    private: // =========================================================================

        u32 _ccount;
        u32 _vcount;

    };

}

#endif
