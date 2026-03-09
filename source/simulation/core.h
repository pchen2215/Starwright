#ifndef __SIMULATION_CORE_H
#define __SIMULATION_CORE_H

// =======================================================================================

#include "packages/all.h"
#include "routines/all.h"
#include "util/locate_tree.h"
#include <exl/thread_pool.h>

#include "generation/galaxy.h"

class Inspector;

namespace sim {

// =======================================================================================
// instance CLASS DEFINITION
// =======================================================================================

    /// <summary>
    /// sim::instance is an encapsulating class wrapper around all data packages and
    /// auxillary information necessary to run an instance of the simulation.
    /// </summary>
    class instance {
        friend class Inspector;
    public: // ===================================================================
        // CONSTRUCTORS

        // Default constructor
        instance():
            _ticks(0) { }

        // Delete copy constructor
        instance(const instance&) = delete;

        // Delete move constructor
        instance(instance&&) = delete;

        // =======================================================================
        // INITIALIZATION AND DEINITIALIZATION

        /// <summary>
        /// Initializes the simulation instance.
        /// </summary>
        void init() {
            // Initialize move context
            constexpr f64 radius = units::ly_to_au(5500);
            exl::rectd area = { -radius, -radius, radius * 2, radius * 2 };
            _loc_tree.init(area);

            // TEMP set date to 3714
            constexpr u32 JANUARY_1_3714 = 1952848800;
            _ticks = JANUARY_1_3714;
            // TEMP
        }

        void deinit();

        // =======================================================================
        // RUNTIME OPERATIONS

        /// <summary>
        /// Runs the simulation for one tick.
        /// </summary>
        /// <param name="tp">A pointer to the thread pool to use for processing,
        /// or nullptr if all processing should be single-threaded.</param>
        void tick(exl::thread_pool* const tp);

        // TEMP
        void generate_galaxy() {
            static bool generated = false;
            if (generated) { return; }
            generated = true;

            exl::random_engine rng;
            gen::galaxy_settings settings;
            std::vector<exl::vec2d> predef;
            predef.emplace_back(0, 0);
            auto systems = gen::generate_stars_pos(rng, settings, predef);
            for (const exl::vec2d& pt: predef) { _move_pkg.test_generate_node(pt); }
            for (const exl::vec2d& pt: systems) { _move_pkg.test_generate_node(pt); }

            for (u64 i = 0; i < systems.size(); i++) {
                const u64 system_id = i * 27;
                _loc_tree.add_node(system_id, _move_pkg[system_id].pos);
                _loc_tree.init_node(system_id, _move_pkg[system_id].pos);
                for (u64 j = 0; j < 27; j++) {
                    _loc_tree.add_entity(system_id + j, system_id);
                }
            }
            _loc_tree.update(_move_pkg, nullptr);
        }
        // TEMP

        // =======================================================================
        // OBSERVERS

        /// <summary>
        /// Accesses the corresponding private data member.
        /// </summary>
        /// <returns>A read-only instance of the data member.</returns>
        constexpr u64 ticks() const {
            return _ticks;
        }

        /// <summary>
        /// Accesses the corresponding private data member.
        /// </summary>
        /// <returns>A read-only instance of the data member.</returns>
        constexpr const move_package& move_pkg() const {
            return _move_pkg;
        }

        /// <summary>
        /// Accesses the corresponding private data member.
        /// </summary>
        /// <returns>A read-only instance of the data member.</returns>
        constexpr const util::locate_tree& loc_tree() const {
            return _loc_tree;
        }

        // =======================================================================
        // OPERATORS

        // Delete copy assignment operator
        instance& operator=(const instance&) = delete;

        // Delete move assignment operator
        instance& operator=(instance&&) = delete;

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        // Simulation data
        u64 _ticks; // the # of ticks (minutes) that have elapsed since the epoch

        // Data packages
        move_package _move_pkg;

        // Utility
        util::locate_tree _loc_tree;

    };

}

// =======================================================================================
#endif
