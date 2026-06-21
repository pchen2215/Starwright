#include "widgets.h"
#include "gui.h"

// ================================================================================================

gui::window_guard::window_guard(const std::string& title, bool* open, const f32 x, const f32 y,
                                const f32 w, const f32 h) {
    ImGui::SetNextWindowPos({ x, y }, ImGuiCond_Once);
    ImGui::SetNextWindowSize({ w * gui::get_dpi(), h * gui::get_dpi() });
    ImGui::Begin(title.data(), open, ImGuiWindowFlags_NoResize);
}

// ================================================================================================
