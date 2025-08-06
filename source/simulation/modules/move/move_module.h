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
    static inline const idx_t FREE = -2;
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
    /// Adds a move component to the module.
    /// </summary>
    /// <param name="id">The ID of the entity associated with the component.</param>
    /// <param name="position">The initial position. If no value is provided,
    /// it will default to (0, 0).</param>
    /// <param name="velocity">The initial velocity. If no value is provided,
    /// it will default to (0, 0).</param>
    /// <returns>The ID of the component.</returns>
    move_ID create_component(entity_ID id, const vec2& position = { 0, 0 },
                             const vec2& velocity = { 0, 0 });

    /// <summary>
    /// Removes a move component from the module.
    /// </summary>
    /// <param name="id">The ID of the component.</param>
    void destroy_component(move_ID id);

    void test_generate_node(const vec2& pos);

private:
    // Component info
    struct component_info { entity_ID entity_id; idx_t outer; idx_t inner; };
    ds::index_map<move_ID, component_info> _component_info_map;

    // Data storage
    MoveTree _tree;
    std::vector<OrbitNode> _nodes;
    ds::index_map<idx_t, move_component> _data;
};

#endif
