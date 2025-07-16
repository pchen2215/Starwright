#ifndef __MOVE_SYSTEM_H
#define __MOVE_SYSTEM_H

// Same-directory headers
#include "include.h"
#include "move_tree.h"
#include "orbit_node.h"

// Other-directory headers
#include "common/data_structures/recycle_array.h"
#include "common/data_structures/id_map.h"
#include "utils/units.h"

class MoveSystem {
    using index_t = uint32;
    static inline const index_t null = -1;
    static inline const index_t FREE_MOVING = -2;
    static inline const index_t NODE = -3;
public:
    MoveSystem();

    /// <summary>
    /// Initializes the system.
    /// </summary>
    /// <param name="area">The area to be managed by the move system.</param>
    void initialize(const BoundingBox& area);

    /// <summary>
    /// Runs the system.
    /// </summary>
    void run();

    /// <summary>
    /// Retrieves an entity's move component from the move system.
    /// </summary>
    /// <param name="id">The move id of the entity.</param>
    /// <returns>The entity's move component.</returns>
    move_component& get_component(moveID id);

    /// <summary>
    /// Retrieves an entity's move component from the move system.
    /// </summary>
    /// <param name="id">The move id of the entity.</param>
    /// <returns>The entity's move component.</returns>
    const move_component& get_component(moveID id) const;

    /// <summary>
    /// Retrieves a list of all entities within a given bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <returns>A vector containing the game ids of all entities within
    /// the bounding box.</returns>
    std::vector<gameID> query(const BoundingBox& bbox) const;

    /// <summary>
    /// Adds an entity to the move system.
    /// </summary>
    /// <param name="id">The game ID of the entity.</param>
    /// <param name="component">The entity's initial move component data.
    /// By default, it will be placed at (0, 0) with no velocity.</param>
    /// <returns>The move ID assigned to the entity.</returns>
    moveID add(gameID id, const move_component& component = { });

    /// <summary>
    /// Removes an entity from the move system.
    /// The entity's ID may be reused in the future whenever another entity
    /// is added to the move system.
    /// </summary>
    /// <param name="id">The move ID of the entity.</param>
    void remove(moveID id);

    void test_generate_node(const vec2& pos);

private:
    // ID handling
    struct id_data { gameID game_id; index_t outer; index_t inner; };
    ds::id_map<id_data> _id_map;

    // Data storage
    MoveTree _tree;
    std::vector<OrbitNode> _nodes;
    ds::recycle_array<move_component, index_t> _data;
};

#endif
