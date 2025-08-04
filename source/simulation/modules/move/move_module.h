#ifndef __MOVE_MODULE_H
#define __MOVE_MODULE_H

// Same-directory headers
#include "include.h"
#include "move_tree.h"
#include "orbit_node.h"

// Other-directory headers
#include "common/data_structures/index_map.h"
#include "utils/units.h"

class MoveModule {
    using idx_t = uint32;
    static inline const idx_t null = -1;
    static inline const idx_t FREE_MOVING = -2;
    static inline const idx_t NODE = -3;
public:
    MoveModule();

    /// <summary>
    /// Initializes the system.
    /// </summary>
    /// <param name="area">The area to be managed by the move module.</param>
    void initialize(const BoundingBox& area);

    /// <summary>
    /// Runs the system.
    /// </summary>
    void run();

    /// <summary>
    /// Retrieves an entity's move component from the move module.
    /// </summary>
    /// <param name="id">The move id of the entity.</param>
    /// <returns>The entity's move component.</returns>
    move_component& get_component(move_ID id);

    /// <summary>
    /// Retrieves an entity's move component from the move module.
    /// </summary>
    /// <param name="id">The move id of the entity.</param>
    /// <returns>The entity's move component.</returns>
    const move_component& get_component(move_ID id) const;

    /// <summary>
    /// Retrieves a list of all entities within a given bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <returns>A vector containing the IDs of all entities within
    /// the bounding box.</returns>
    std::vector<entity_ID> query(const BoundingBox& bbox) const;

    /// <summary>
    /// Adds an entity to the move module.
    /// </summary>
    /// <param name="id">The entity's ID.</param>
    /// <param name="component">The entity's initial move component data.
    /// By default, it will be placed at (0, 0) with no velocity.</param>
    /// <returns>The move ID assigned to the entity.</returns>
    move_ID add(entity_ID id, const move_component& component = { });

    /// <summary>
    /// Removes an entity from the move module.
    /// The entity's ID may be reused in the future whenever another entity
    /// is added to the move module.
    /// </summary>
    /// <param name="id">The move ID of the entity.</param>
    void remove(move_ID id);

    void test_generate_node(const vec2& pos);

private:
    // ID handling
    struct id_data { entity_ID entity_id; idx_t outer; idx_t inner; };
    ds::index_map<move_ID, id_data> _id_map;

    // Data storage
    MoveTree _tree;
    std::vector<OrbitNode> _nodes;
    ds::index_map<idx_t, move_component> _data;
};

#endif
