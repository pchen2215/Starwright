#ifndef __GUI_WIDGETS_H
#define __GUI_WIDGETS_H

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace gui::scoped {

// ================================================================================================

    struct window {

        static constexpr ImGuiWindowFlags FLAGS_DEFAULT = 0;
        
        window() = delete;
        window(const window&) = delete;
        ~window();

        // Begins the window with automatic sizing
        window(const std::string& title, bool* open, mat::vec2f pos,
               ImGuiWindowFlags flags = FLAGS_DEFAULT);

        // Begins the window with set sizing, takes dimensions before DPI scaling
        window(const std::string& title, bool* open, mat::vec2f pos, mat::vec2f dim,
               ImGuiWindowFlags flags = FLAGS_DEFAULT);

    };

// ================================================================================================

    struct child {

        static constexpr ImGuiChildFlags FLAGS_DEFAULT = 0;

        child() = delete;
        child(const child&) = delete;
        ~child();

        // Begins the child with set sizing, takes dimensions before DPI scaling
        child(const std::string& title, mat::vec2f dim,
              ImGuiChildFlags flags = FLAGS_DEFAULT);

    };

// ================================================================================================

}

#endif
