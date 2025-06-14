#ifndef __MOVE_SYSTEM_H
#define __MOVE_SYSTEM_H

#include "move_node/move_node.h"
#include "move_tree/move_tree.h"

#include "components/move.h"
#include "systems/id.h"
#include "utils/data_structures/recycle_array.h"
#include "utils/units.h"

class MoveSystem {
public:
    // TODO: formalize ctor
    MoveSystem(): _tree(*this, BoundingBox({ vec2{ -5500 * units::LY_TO_AU, 5500 * units::LY_TO_AU },
                                             vec2{ 5500 * units::LY_TO_AU, -5500 * units::LY_TO_AU } })) { }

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
    /// Retrieves a list of all entities within a certain radius around a point.
    /// </summary>
    /// <param name="pt">The point.</param>
    /// <param name="r">The radius.</param>
    /// <returns>A vector containing the game ids of all entities within
    /// the radius around the point.</returns>
    std::vector<gameID> query(const vec2& pt, double r) const;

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

private:
    struct id_data { gameID game_id; };
    recycle_array<id_data, moveID> _id_map;

    // EVERYTHING BELOW THIS POINT HAS TO BE REWORKED WHEN THE MOVE SYSTEM IS FORMALLY IMPLEMENTED

    MoveTree _tree;
    recycle_array<component::move, moveID> _data;
};

#endif
