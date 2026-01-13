#ifndef __MOVE_CONTEXT_H
#define __MOVE_CONTEXT_H

// Higher-level headers
#include "common/data_structures/slot_map.h"
#include "common/math/rect.h"
#include "common/math/vec2.h"
#include "simulation/utility/quadtree.h"
#include "statedata/move.h"

// Forward declarations
class ctxproc;

namespace ctx {

    /// <summary>
    /// ctx::kmove wraps a sd::move instance with data required by the orbit
    /// procedure to update move data for objects undertaking a kepler orbit.
    /// </summary>
    struct kmove {
        sd::move move;
        vec2 delta_v;
        float mass = 0;
        uint32 num_satellites = 0;
    };

    /// <summary>
    /// ctx::MoveStorage is the storage container for simulation move data.
    /// It handles all data organization for move data in the simulation world.
    /// </summary>
    class MoveStorage {
        friend class ctxproc;
        using idx_t = uint32;
        static constexpr idx_t NULL_IDX = UINT32_MAX;
        static constexpr idx_t KMOVE_MAX = 2000000;
    public:
        MoveStorage() = default;

        /// <summary>
        /// Initializes the storage.
        /// </summary>
        /// <param name="area">The area to be managed by the storage.</param>
        void initialize(rect area);

        /// <summary>
        /// Creates a new move data instance. Kepler move data must be created
        /// using the specialized kepler data creation procedure instead.
        /// </summary>
        /// <param name="pos">The position component of the move data.</param>
        /// <param name="vel">The velocity component of the move data.</param>
        /// <returns>The ID of the new move data instance.</returns>
        id_t create_data(vec2 pos, vec2 vel);

        /// <summary>
        /// Retrieves a move data instance from the module.
        /// </summary>
        /// <param name="id">The ID of the data instance.</param>
        /// <returns>The move data.</returns>
        sd::move& get_data(id_t id);

        /// <summary>
        /// Retrieves a move data instance from the module.
        /// </summary>
        /// <param name="id">The ID of the data instance.</param>
        /// <returns>The move data.</returns>
        const sd::move& get_data(id_t id) const;

        /// <summary>
        /// Destroys a move data instance. Kepler move data cannot be deleted
        /// individually and must be deleted by terminating the entire move storage.
        /// </summary>
        /// <param name="id">The ID of the data instance to destroy.</param>
        void destroy_component(id_t id);

        /// <summary>
        /// Retrieves a list of all move data within a given bounding box. The list
        /// is not guaranteed to be in any particular sorted order.
        /// <param name="bbox">The bounding box.</param>
        /// <returns>A reference to a vector containing the ID of all move data
        /// within the provided bounding box.</returns>
        const std::vector<id_t>& query(rect bbox) const;

        // TEMP
        void test_generate_node(vec2 pos);
        void test_generate_node_finish() {
            for (int i = 0; i < _kmove_data.size(); i++) {
                _tree.attach(i);
            }
        }
        // TEMP

    private:
        // Data storage
        Quadtree _tree;
        ds::slot_map<sd::move> _move_data;

        // Kepler move data
        std::vector<kmove> _kmove_data;
        std::vector<size_t> _kmove_chunks;
    };

}

#endif
