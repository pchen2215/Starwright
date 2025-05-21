#ifndef __ORBIT_TREE_H
#define __ORBIT_TREE_H

#include "entity/entity.h"
#include "component/move.h"
#include "utils/vec2.h"

class OrbitTree {
public:
    OrbitTree() = delete;

    /// <summary>
    /// Value constructor.
    /// </summary>
    /// <param name="root">The static-position root entity of the OrbitTree.</param>
    OrbitTree(entity root, const component::move& move, float mass);

    /// <summary>
    /// Retrieves the move component of the root entity.
    /// </summary>
    /// <returns>A const reference to the root's move component.</returns>
    const component::move& get_l0() const;

    /// <summary>
    /// Retrieves the move component of a specified l1 entity.
    /// </summary>
    /// <param name="e">The entity whose move component to get.</param>
    /// <returns>A const reference to the entity's move component.</returns>
    const component::move& get_l1(entity e) const;

    /// <summary>
    /// Retrieves the move component of a specified l2 entity.
    /// </summary>
    /// <param name="e">The entity whose move component to get.</param>
    /// <returns>A const reference to the entity's move component.</returns>
    const component::move& get_l2(entity e) const;

    /// <summary>
    /// Adds a level 1 entity to the OrbitTree. 
    /// The entity's anchor will be the root.
    /// </summary>
    /// <param name="e">The entity to add.</param>
    /// <param name="move">The move component data of the entity.</param>
    /// <param name="mass">The mass of the entity.</param>
    void add_l1(entity e, const component::move& move, float mass);

    /// <summary>
    /// Adds a level 2 entity to the OrbitTree. 
    /// The entity's anchor will be the most recently-added l1 entity.
    /// </summary>
    /// <param name="e">The entity to add.</param>
    /// <param name="move">The move component data of the entity.</param>
    /// <param name="mass">The mass of the entity.</param>
    void add_l2(entity e, const component::move& move, float mass);

    /// <summary>
    /// Processes the OrbitTree.
    /// </summary>
    void process();
private:
    struct root_node {
        component::move move;
        float mass = 0.0f;
    };
    struct l1_node {
        component::move move;
        vec2 delta_v;
        float mass = 0.0f;
        uint16_t l2_begin = 0;
        uint16_t l2_end = 0;
    };
    struct l2_node {
        component::move move;
        vec2 delta_v;
        float mass = 0.0f;
    };

    root_node _root;
    entity _root_entity;
    std::vector<l1_node> _l1;
    std::vector<l2_node> _l2;
    std::unordered_map<entity, size_t> _l1_entities;
    std::unordered_map<entity, size_t> _l2_entities;
};

/// <summary>
/// Asynchronously processes a vector of OrbitTrees.
/// </summary>
/// <param name="trees">The OrbitTrees to process.</param>
void async_process(std::vector<OrbitTree>& trees);

#endif
