#pragma once
#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace ui {

    struct window {
        std::string title;
        std::string subtitle;

        ImGuiWindowFlags flags = 0;
        bool show_header = true;
        bool is_open = true;

        struct scope {
            scope() = delete;
            scope(const scope&) = delete;
            ~scope();

            [[nodiscard]] scope(window& w, mat::vec2f pos, mat::vec2f dim);
        };
    };

}
