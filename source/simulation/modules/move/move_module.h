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
    static const idx_t null = -1;
    static const idx_t FREE = -2;
    static const idx_t NODE = -3;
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
    /// Retrieves a move state from the module.
    /// </summary>
    /// <param name="id">The ID of the state.</param>
    /// <returns>The move state.</returns>
    move_state& get_state(move_ID id);

    /// <summary>
    /// Retrieves a move state from the module.
    /// </summary>
    /// <param name="id">The ID of the state.</param>
    /// <returns>The move state.</returns>
    const move_state& get_state(move_ID id) const;

    /// <summary>
    /// Retrieves a list of all move objects within a given bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <returns>A vector containing the IDs of all move objects within
    /// the bounding box.</returns>
    std::vector<move_ID> query(const BoundingBox& bbox) const;

    // TEMP
    move_ID create_state(const vec2& position = { 0, 0 },
                         const vec2& velocity = { 0, 0 });

    void destroy_component(move_ID id);

    void test_generate_node(const vec2& pos);
    // TEMP

private:
    // State info
    struct state_info { move_ID id; idx_t outer; idx_t inner; };
    ds::index_map<move_ID, state_info> _state_info_map;

    // Data storage
    MoveTree _tree;
    std::vector<OrbitNode> _nodes;
    ds::index_map<idx_t, move_state> _free_data;
};

#endif
