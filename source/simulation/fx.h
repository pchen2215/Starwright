#ifndef __SIM_FX_H
#define __SIM_FX_H

#include "locate_grid.h"
#include "engine/ecs/ecs.h"

namespace sim::fx {

// ================================================================================================
// BASE STRUCT

    struct fx {
        virtual ~fx() = default;
        virtual void exec(entt::registry& reg) = 0;
    };

// ================================================================================================
// GBODY SPAWNERS

    // TEMP - eventually convert this to activate an inactive system
    struct spawn_system: public fx {
        locate_grid* lgrid = nullptr;
        mat::vec2d pos;

        void exec(entt::registry& reg) override;
    };

}

#endif
