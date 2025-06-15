#ifndef __MOVE_SYSTEM_H
#define __MOVE_SYSTEM_H

#include "move_tree/move_tree.h"
#include "orbit_node/orbit_node.h"

#include "components/move.h"
#include "systems/id.h"
#include "utils/data_structures/recycle_array.h"
#include "utils/units.h"

class MoveSystem {
    using index_t = uint32_t;
    static inline const index_t null = -1;
    static inline const index_t FREE_MOVING = -2;
    static inline const index_t NODE = -3;
public:
    // TODO: formalize ctor
    MoveSystem(): _tree(*this, BoundingBox({ vec2{ -5500 * units::LY_TO_AU, 5500 * units::LY_TO_AU },
                                             vec2{ 5500 * units::LY_TO_AU, -5500 * units::LY_TO_AU } })) { }

    /// <summary>
    /// Runs the move system.
    /// </summary>
    void run();

    /// <summary>
    /// Retrieves an entity's move component from the move system.
    /// </summary>
    /// <param name="id">The move id of the entity.</param>
    /// <returns>The entity's move component.</returns>
    component::move& get_component(moveID id);

    /// <summary>
    /// Retrieves an entity's move component from the move system.
    /// </summary>
    /// <param name="id">The move id of the entity.</param>
    /// <returns>The entity's move component.</returns>
    const component::move& get_component(moveID id) const;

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
    moveID add(gameID id, const component::move& component = { });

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
    recycle_array<id_data, moveID> _id_map;

    // Data storage
    MoveTree _tree;
    recycle_array<OrbitNode, moveID> _nodes;
    recycle_array<component::move, moveID> _data;
};

#endif
