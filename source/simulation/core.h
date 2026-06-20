#ifndef __SIMULATION_CORE_H
#define __SIMULATION_CORE_H

#include "ecs/ecs.h"
#include "util/sys_grid.h"

#include "generation/galaxy.h"
#include "util/calendar_time.h"

#include "fx.h"

namespace sim { class view; }

namespace sim {

// ================================================================================================
// instance CLASS DEFINITION

    /// <summary>
    /// sim::instance is an encapsulating class wrapper around all data packages and
    /// auxillary information necessary to run an instance of the simulation.
    /// </summary>
    class instance {
    public: // ===============================================================================

        friend class view;

        // Default constructor
        instance():
            _tick(0) { }

        // Delete copy ctors
        instance(const instance&) = delete;
        instance(instance&&) = delete;

        // Delete assignment operators
        instance& operator=(const instance&) = delete;
        instance& operator=(instance&&) = delete;

        void init() {
            _registry.init();

            // TEMP set date to 3714
            constexpr u32 JANUARY_1_3714 = MINUTES_IN_YEAR * 3713;
            _tick = JANUARY_1_3714;
            // TEMP
        }

        void deinit();

        // ===================================================================================
        // RUNTIME OPERATIONS

        /// <summary>
        /// Runs the simulation for one tick.
        /// </summary>
        void run();

        // TEMP
        void generate_galaxy() {
            static bool generated = false;
            if (generated) { return; }
            generated = true;

            gen::galaxy_settings settings;
            std::vector<mat::vec2d> predef;
            predef.emplace_back(0, 0);
            auto systems = gen::generate_stars_pos(settings, predef);

            f64 max = 0;
            for (const mat::vec2d& pt: systems) {
                max = std::max(max, pt.x);
                max = std::max(max, pt.y);
            }
            max += units::ly_to_au(1);
            _sys_grid.init(100, max * 2);

            // systems.resize(4000);
            for (const mat::vec2d pt: systems) {
                fx::spawn_system spawner;
                spawner.sgrid = &_sys_grid;
                spawner.pos = pt;
                spawner.exec(_registry);
            }
        }
        // TEMP

        u64 _tick;
        ecs::registry _registry;

        util::sys_grid _sys_grid;

    private: // ==============================================================================


    };

}

#endif
