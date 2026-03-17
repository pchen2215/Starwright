#ifndef __MOVE_CONTROL_H
#define __MOVE_CONTROL_H

// =======================================================================================

#include "simulation/util/schedule.h"

namespace sim { class move_package; }
namespace sim::util { class locate_tree; }

namespace sim::ctl {

// =======================================================================================
// move_control CLASS DEFINITION
// =======================================================================================

    class move_control {
    private: // ==================================================================
        // SCHEDULE ITEMS

        // Used to set the constant velocity of a FTL jump
        struct sch_ftl_d {
            u64 id = exl::U64_MAX;
            exl::vec2d vel;
        };

        // Used to truncate velocity on final tick of FTL jump to avoid overshoot
        struct sch_ftl_a1 {
            u64 id = exl::U64_MAX;
            exl::vec2d pos; // destination
        };

        // Used to terminate a FTL jump
        struct sch_ftl_a2 {
            u64 id = exl::U64_MAX;
            u64 sys = exl::U64_MAX;
        };

        // =======================================================================
        // STANCES


    public: // ===================================================================
        // RUNTIME FUNCTIONALITY

        void run(move_package& pkg, util::locate_tree& ltree, const u64 t);

        // =======================================================================
        // FTL JUMP SCHEDULING

        /// <summary>
        /// Schedules an FTL jump for an entity between two locations.
        /// </summary>
        /// <param name="id">The move package ID of the entity.</param>
        /// <param name="t">The current simulation tick.</param>
        /// <param name="spd">The speed of the FTL jump.</param>
        /// <param name="start">The start position of the jump.</param>
        /// <param name="end">The end position of the jump.</param>
        /// <param name="end_sys">The system where the jump terminates.</param>
        void schedule_ftl(const u64 id, const u64 t, const u64 spd,
                          const exl::vec2d start, const exl::vec2d end,
                          const u64 end_sys);

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        // FTL schedules
        util::schedule<sch_ftl_d> _ftl_sch_d;
        util::schedule<sch_ftl_a1> _ftl_sch_a1;
        util::schedule<sch_ftl_a2> _ftl_sch_a2;

    };

}

// =======================================================================================
#endif
