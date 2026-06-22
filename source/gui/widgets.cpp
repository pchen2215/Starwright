#include "widgets.h"
#include "gui.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

// ================================================================================================

static constexpr ImGuiWindowFlags DEFAULT_WIN_FLAGS = ImGuiWindowFlags_NoResize;

gui::scoped::window::~window() {
    ImGui::End();
}

gui::scoped::window::window(const std::string& title, bool* open, const mat::vec2f pos) {
    ImGui::SetNextWindowPos({ pos.x, pos.y }, ImGuiCond_Once);
    ImGui::Begin(title.data(), open, ImGuiWindowFlags_AlwaysAutoResize);
}

gui::scoped::window::window(const std::string& title, bool* open, const mat::vec2f pos,
                            const mat::vec2f dim) {
    ImGui::SetNextWindowPos({ pos.x, pos.y }, ImGuiCond_Once);
    ImGui::SetNextWindowSize({ dim.x * gui::get_dpi(), dim.y * gui::get_dpi() });
    ImGui::Begin(title.data(), open, DEFAULT_WIN_FLAGS);
}

// ================================================================================================
