#ifndef __MOVE_MODULE_H
#define __MOVE_MODULE_H

// Same-directory headers
#include "include.h"
#include "move_tree.h"

// Other-directory headers
#include "common/data_structures/index_map.h"
#include "simulation/components/move_component.h"
#include "simulation/components/orbit_move_component.h"

/// <summary>
/// Class MoveModule is the system module for the move component. It handles
/// component organization for movement components in the simulation world.
/// </summary>
class MoveModule {
    using idx_t = uint32;
    static constexpr idx_t null = -1;
    static constexpr idx_t ORBIT_MAX = 2000000;
    friend class ctxbuild;
public:
    MoveModule();

    /// <summary>
    /// Initializes the module.
    /// </summary>
    /// <param name="area">The area to be managed by the module.</param>
    void initialize(const AABB& area);

    /// <summary>
    /// Retrieves a move component from the module.
    /// </summary>
    /// <param name="id">The ID of the component.</param>
    /// <returns>The move component.</returns>
    move_cmp& get_component(move_ID id);

    /// <summary>
    /// Retrieves a move component from the module.
    /// </summary>
    /// <param name="id">The ID of the component.</param>
    /// <returns>The move component.</returns>
    const move_cmp& get_component(move_ID id) const;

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
        for (int i = 0; i < _orbit_components.size(); i++) {
            _tree.attach(i);
        }
        _components.insert();
        _components[0].velocity = { 1.0 / 1440, 1.0 / 1440 };
        _tree.attach(ORBIT_MAX);
    }
    // TEMP

private:
    // Data storage
    MoveTree _tree;
    ds::index_map<move_ID, move_cmp> _components;

    // Set-orbit data
    std::vector<orbit_move_cmp> _orbit_components;
    std::vector<size_t> _orbit_chunks;
};

#endif
