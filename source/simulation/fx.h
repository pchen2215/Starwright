#ifndef __SIM_FX_H
#define __SIM_FX_H

#include "ecs/ecs.h"
#include "locate_grid.h"

namespace sim::fx {

// ================================================================================================
// BASE STRUCT

    struct fx {
        virtual ~fx() = default;
        virtual void exec(ecs::registry& reg) = 0;
    };

// ================================================================================================
// GBODY SPAWNERS

    struct spawn_planet: public fx {
        locate_grid* lgrid = nullptr;

        void exec(ecs::registry& reg) override;

    };

    struct spawn_system: public fx {
        locate_grid* lgrid = nullptr;
        mat::vec2d pos;

        void exec(ecs::registry& reg) override;
    };

}

#endif
