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
    /// Creates a new move component. Set-orbit move components should be
    /// created using the specialized orbit creation procedure instead.
    /// </summary>
    /// <typeparam name="...Args">The constructor argument types.</typeparam>
    /// <param name="args">The constructor arguments.</param>
    /// <returns>The ID of the new move component.</returns>
    template <typename... Args>
    move_ID create_component(Args&&... args);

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
    /// Destroys a move component. Set-orbit move components cannot be
    /// deleted individually and must be deleted by terminating the entire
    /// move module.
    /// </summary>
    /// <param name="id">The ID of the component to destroy.</param>
    void destroy_component(move_ID id);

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
        create_component(vec2(), vec2(1.0 / 1440, 1.0 / 1440));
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

template <typename... Args>
move_ID MoveModule::create_component(Args&&... args) {
    move_ID id = ORBIT_MAX + _components.insert(std::forward<Args>(args)...);
    _tree.attach(id);
    return id;
}

#endif
