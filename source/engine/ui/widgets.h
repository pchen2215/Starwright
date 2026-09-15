#pragma once

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace ui::scoped {

// ================================================================================================

    struct child {

        static constexpr ImGuiChildFlags FLAGS_DEFAULT = 0;

        child() = delete;
        child(const child&) = delete;
        ~child();

        // Begins the child with set sizing, takes dimensions in render px
        child(const std::string& title, mat::vec2f dim,
              ImGuiChildFlags flags = FLAGS_DEFAULT);

    };

// ================================================================================================

    struct tab_container {
        tab_container() = delete;
        tab_container(const tab_container&) = delete;
        ~tab_container();

        // Begins the tab container, will fill all available space in current scope
        tab_container(const std::string& title);

        bool begin_tab(const std::string& title);
        void end_tab();
    };

// ================================================================================================

}
