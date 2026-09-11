#include "menus.h"
#include "sizes.h"
#include "engine/ui/metrics.h"
#include "engine/ui/widgets.h"

// ================================================================================================

void ui::menu_manager::planet_menu::open(const sim::state& sim) {
    using namespace ecs;
    const registry& reg = sim.registry;

    const std::string& pname = reg.get_component<cmp::name>(id).val;
    ui::scoped::window win(pname, &keep_open, init_pos, ui::metrics[PLANET_MENU]);
}

void ui::menu_manager::planet_menu::cleanup(menu_manager* man) {
    man->_already_open.erase(id);
}

// ================================================================================================
