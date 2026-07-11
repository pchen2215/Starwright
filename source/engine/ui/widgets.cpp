#include "widgets.h"

// ================================================================================================

static constexpr ImGuiWindowFlags WIN_FLAGS_BASE = ImGuiWindowFlags_NoResize;

ui::scoped::window::~window() { ImGui::End(); }

ui::scoped::window::window(const std::string& title, bool* open, mat::vec2f pos,
                            ImGuiWindowFlags flags) {
    ImGui::SetNextWindowPos({ pos.x, pos.y }, ImGuiCond_Once);
    ImGui::Begin(title.data(), open, WIN_FLAGS_BASE | ImGuiWindowFlags_AlwaysAutoResize);
}

ui::scoped::window::window(const std::string& title, bool* open, mat::vec2f pos, mat::vec2f dim,
                            ImGuiWindowFlags flags) {
    ImGui::SetNextWindowPos({ pos.x, pos.y }, ImGuiCond_Once);
    ImGui::SetNextWindowSize({ dim.x, dim.y });
    ImGui::Begin(title.data(), open, WIN_FLAGS_BASE | flags);
}

// ================================================================================================

static constexpr ImGuiChildFlags CHILD_FLAGS_BASE = ImGuiChildFlags_Borders;

ui::scoped::child::~child() { ImGui::EndChild(); }

ui::scoped::child::child(const std::string& title, mat::vec2f dim,
                          ImGuiChildFlags flags) {
    ImGui::BeginChild(title.data(), { dim.x, dim.y }, CHILD_FLAGS_BASE | flags);
}

// ================================================================================================
