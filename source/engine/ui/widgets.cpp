#include "widgets.h"
#include "style.h"
#include "metrics.h"

// ================================================================================================

static constexpr ImGuiChildFlags CHILD_FLAGS_BASE = ImGuiChildFlags_Borders;

ui::scoped::child::~child() { ImGui::EndChild(); }

ui::scoped::child::child(const std::string& title, mat::vec2f dim,
                          ImGuiChildFlags flags) {
    ImGui::BeginChild(title.data(), { dim.x, dim.y }, CHILD_FLAGS_BASE | flags);
}

// ================================================================================================

ui::scoped::tab_container::~tab_container() { ImGui::EndTabBar(); }

ui::scoped::tab_container::tab_container(const std::string& title) {
    ui::scoped::style sty;
    sty.push_var(ImGuiStyleVar_ItemInnerSpacing, ui::metrics.dp(2), ui::metrics.dp(2));
    ImGui::BeginTabBar(title.data());
}

bool ui::scoped::tab_container::begin_tab(const std::string& title) {
    ui::scoped::style sty;
    sty.push_var(ImGuiStyleVar_ItemSpacing, 0, ui::metrics.dp(2));
    sty.push_var(ImGuiStyleVar_ItemInnerSpacing, ui::metrics.dp(2), ui::metrics.dp(2));
    if (ImGui::BeginTabItem(title.data())) {
        sty.push_var(ImGuiStyleVar_ChildBorderSize, 0);
        sty.push_var(ImGuiStyleVar_WindowPadding, ui::metrics.dp(4), ui::metrics.dp(4));
        ImGui::BeginChild((title + " CHILD WINDOW").data(), ImGui::GetContentRegionAvail(),
                          ImGuiChildFlags_AlwaysUseWindowPadding);
        return true;
    } else return false;
}

void ui::scoped::tab_container::end_tab() {
    ImGui::EndChild();
    ImGui::EndTabItem();
}

// ================================================================================================
