#ifndef __MOVE_MODULE_H
#define __MOVE_MODULE_H

// Same-directory headers
#include "include.h"
#include "move_tree.h"

// Other-directory headers
#include "common/data_structures/index_map.h"
#include "simulation/procedures/movement.h"
#include "utils/units.h"

// TEMP
#define system_ID ID
#define body_ID ID

/// <summary>
/// Class MoveModule handles movement behavior and collision detection for all
/// entities in the simulation world (the galaxy). The module operates on internal move
/// objects. The module operates solely on arguments passed into it through the public
/// member functions and requires no references to external modules to operate.
/// </summary>
class MoveModule {
    using idx_t = uint32;
    static constexpr idx_t null = -1;
    static constexpr idx_t FREE = -2;
public:
    MoveModule();

    /// <summary>
    /// Initializes the system.
    /// </summary>
    /// <param name="area">The area to be managed by the move module.</param>
    void initialize(const AABB& area);

    /// <summary>
    /// Runs the system.
    /// </summary>
    void run();

    /// <summary>
    /// Retrieves an object's move state from the module. A move state contains the
    /// current position and velocity of a move object.
    /// </summary>
    /// <param name="id">The ID of the object.</param>
    /// <returns>The move state.</returns>
    const comp::move_state& get_state(move_ID id) const;

    /// <summary>
    /// Retrieves a list of all move objects within a given bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <returns>A vector containing the IDs of all move objects within
    /// the bounding box.</returns>
    std::vector<move_ID> query(const AABB& bbox) const;

    // TEMP
    void test_generate_node(const vec2& pos);
    void test_generate_node_finish() {
        for (int i = 0; i < _orbit_states.size(); i++) {
            _tree.attach(i);
        }
    }
    // TEMP

private:
    // Object info
    struct object_info {
        move_object_type type = NONE;
        ID id = id::null;
        idx_t outer = null;
        idx_t inner = null;
    };
    ds::index_map<move_ID, object_info> _object_info_map;

    // Data storage
    MoveTree _tree;
    std::vector<comp::orbit_state> _orbit_states;
    std::vector<size_t> _chunks;
};

#endif
