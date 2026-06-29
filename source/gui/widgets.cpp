#include "widgets.h"
#include "gui.h"

// ================================================================================================

static constexpr ImGuiWindowFlags WIN_FLAGS_BASE = ImGuiWindowFlags_NoResize;

gui::scoped::window::~window() { ImGui::End(); }

gui::scoped::window::window(const std::string& title, bool* open, mat::vec2f pos,
                            ImGuiWindowFlags flags) {
    ImGui::SetNextWindowPos({ pos.x, pos.y }, ImGuiCond_Once);
    ImGui::Begin(title.data(), open, WIN_FLAGS_BASE | ImGuiWindowFlags_AlwaysAutoResize);
}

gui::scoped::window::window(const std::string& title, bool* open, mat::vec2f pos, mat::vec2f dim,
                            ImGuiWindowFlags flags) {
    dim *= gui::get_dpi();
    ImGui::SetNextWindowPos({ pos.x, pos.y }, ImGuiCond_Once);
    ImGui::SetNextWindowSize({ dim.x, dim.y });
    ImGui::Begin(title.data(), open, WIN_FLAGS_BASE | flags);
}

// ================================================================================================

static constexpr ImGuiChildFlags CHILD_FLAGS_BASE = ImGuiChildFlags_Borders;

gui::scoped::child::~child() { ImGui::EndChild(); }

gui::scoped::child::child(const std::string& title, mat::vec2f dim,
                          ImGuiChildFlags flags) {
    dim *= gui::get_dpi();
    ImGui::BeginChild(title.data(), { dim.x, dim.y }, CHILD_FLAGS_BASE | flags);
}

// ================================================================================================
