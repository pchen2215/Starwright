#ifndef __SIMULATION_VIEW_H
#define __SIMULATION_VIEW_H

// =======================================================================================

#include "data/sdat/move.h"
#include <exl/rect.h>

namespace sim { class instance; }

// TEMP
#include "statedata/timestamp.h"
enum class obj_type {
    STAR, PLANET, MOON
};
// TEMP

namespace sim {

    class view {
    public: // ===================================================================
        // CONSTRUCTORS

        // Delete default constructor
        view() = delete;

        // Value constructor
        view(const instance& inst):
            _inst(inst) { }

        // =======================================================================
        // MOVE DATA QUERYING

        /// <summary>
        /// Queries the move data of the specified entity in the galaxy. The
        /// provided ID must refer to a valid entity.
        /// </summary>
        /// <param name="id">The ID of the entity.</param>
        /// <returns>The move data.</returns>
        const sdat::move& query_move(const u64 id) const;

        /// <summary>
        /// Queries the simulation map.
        /// </summary>
        /// <param name="area">The bounding box to query.</param>
        /// <returns>The ID of all entities within the bounding box.</returns>
        const std::vector<u64>& query_map(const exl::rectd area) const;

        // =======================================================================
        // TEMP

        // TEMP
        const std::vector<u64>& query_map_shallow(const exl::rectd area) const;
        obj_type query_object_type(u64 obj) const;
        std::string query_object_name(u64 obj) const;
        f64 query_object_size(u64 obj) const;
        sd::Timestamp query_timestamp() const;
        // TEMP

    private: // ==================================================================
        // UNDERLYING REFERENCE

        const instance& _inst;

    };

}

// =======================================================================================
#endif
