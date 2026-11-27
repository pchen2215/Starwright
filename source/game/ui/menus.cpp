#include "menus.h"
#include "sizes.h"
#include "engine/ui/ui.h"
#include "simulation/misc_components.h"

// ================================================================================================

void ui::menu_manager::planet_menu::open(const sim::state& sim) {
    const entt::registry& reg = sim.registry;

    win.title = reg.get<cmp::name>(entity).val;
    // TODO: get subtitle ("Main sequence star", "Rocky terrestrial planet", "Ice giant", etc)
    {
        scoped::style sty;
        sty.push_var(ImGuiStyleVar_WindowPadding, 0, 0);
        window::scope scope(win, init_pos, ui::metrics[PLANET_MENU]);
        sty.pop_vars(1);

        {
            ui::scoped::tab_container tabs(win.title + "TAB BAR");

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
    man->_already_open.erase(entity);
}

// ================================================================================================
