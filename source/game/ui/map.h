#pragma once

#include "menus.h"
#include "camera.h"
#include "simulation/core.h"

namespace ui {

    struct map {
        camera cam;
        entt::entity following = entt::null;

        void open(const sim::state& sim, mat::vec2f dim, menu_manager& menus);
    };

}
