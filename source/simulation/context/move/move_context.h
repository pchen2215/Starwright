#ifndef __MOVE_CONTEXT_H
#define __MOVE_CONTEXT_H

// Same-directory headers
#include "move_tree.h"

// Other-directory headers
#include "common/data_structures/slot_map.h"
#include "simulation/components/move_component.h"

/// <summary>
/// Class MoveContext is the context module for move components.
/// It handles component organization for movement components in the
/// simulation world.
/// </summary>
class MoveContext { CONTEXT_MODULE;
    using idx_t = uint32;
    static constexpr idx_t NULL_IDX = UINT32_MAX;
    static constexpr idx_t ORBIT_MAX = 2000000;
public:
    MoveContext() = default;

    /// <summary>
    /// Initializes the module.
    /// </summary>
    /// <param name="area">The area to be managed by the module.</param>
    void initialize(const AABB& area);

    /// <summary>
    /// Creates a new move component. Set-orbit move components should be
    /// created using the specialized orbit creation procedure instead.
    /// </summary>
    /// <param name="pos">The position of the new component.</param>
    /// <param name="vel">The velocity of the new component.</param>
    /// <returns>The ID of the new move component.</returns>
    id_t create_component(const vec2& pos, const vec2& vel);

    /// <summary>
    /// Retrieves a move component from the module.
    /// </summary>
    /// <param name="id">The ID of the component.</param>
    /// <returns>The move component.</returns>
    cmp::move& get_component(id_t id);

    /// <summary>
    /// Retrieves a move component from the module.
    /// </summary>
    /// <param name="id">The ID of the component.</param>
    /// <returns>The move component.</returns>
    const cmp::move& get_component(id_t id) const;

    /// <summary>
    /// Destroys a move component. Set-orbit move components cannot be
    /// deleted individually and must be deleted by terminating the entire
    /// move context.
    /// </summary>
    /// <param name="id">The ID of the component to destroy.</param>
    void destroy_component(id_t id);

    /// <summary>
    /// Retrieves a list of all move components within a given bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <returns>A vector containing the IDs of all move components within
    /// the bounding box.</returns>
    std::vector<id_t> query(const AABB& bbox) const;

    // TEMP
    void test_generate_node(const vec2& pos);
    void test_generate_node_finish() {
        for (int i = 0; i < _orbit_components.size(); i++) {
            _tree.attach(i);
        }
    }
    // TEMP

private:
    // Data storage
    MoveTree _tree;
    ds::slot_map<cmp::move> _components;

    // Set-orbit data
    std::vector<cmp::orbit_move> _orbit_components;
    std::vector<size_t> _orbit_chunks;
};

#endif
