#include "menus.h"
#include "sizes.h"
#include "engine/ui/ui.h"

// ================================================================================================

void ui::menu_manager::planet_menu::open(const sim::state& sim) {
    using namespace ecs;
    const registry& reg = sim.registry;

    const std::string& pname = reg.get_component<cmp::name>(id).val;
    {
        ui::scoped::style sty;
        sty.push_var(ImGuiStyleVar_WindowPadding, ui::metrics.dp(2), ui::metrics.dp(2));
        ui::scoped::window win(pname, &keep_open, init_pos, ui::metrics[PLANET_MENU]);
        sty.pop_all();

        {
            ui::scoped::tab_container tabs(pname + "TAB BAR");

            if (tabs.begin_tab("Tab 1")) {

                ImGui::Button("Button 1");
                ImGui::Button("Button 2");
                ImGui::Button("Button 3");

                ImGui::SameLine();
                ImGui::Button("Button 4");

                tabs.end_tab();
            }

            if (tabs.begin_tab("Tab 2")) {

                tabs.end_tab();
            }

            if (tabs.begin_tab("Tab 3")) {

                tabs.end_tab();
            }
        }
    }
}

void ui::menu_manager::planet_menu::cleanup(menu_manager* man) {
    man->_already_open.erase(id);
}

// ================================================================================================
