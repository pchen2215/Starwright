#ifndef __MOVE_TREE_H
#define __MOVE_TREE_H

#include "components.h"
#include "entity/entity.h"
#include "utils/vec2.h"
#include "game/defines.h"

/// <summary>
/// Class MoveTree is the primary container used by the move system of the
/// simulation. Each MoveTree handles all movement updates, collision checking,
/// and gravitational influence for a single star and its nested moving entities.
/// </summary>
class MoveTree {
public:

    /// TODO:
    /// Delete the default constructor and replace it with a value constructor.
    /// The constructor should take a reference to the database and which star to construct the tree for.
    MoveTree();

    /// <summary>
    /// Processes all movement updates for entities handled by the OrbitTree.
    /// </summary>
    void process();

    /// <summary>
    /// Attaches an entity to the MoveTree.
    /// </summary>
    /// <param name="e">The entity to attach.</param>
    /// <param name="move">The entity's current move component.</param>
    void attach(entity e, const component::move& move);

    /// <summary>
    /// Detaches an entity from the MoveTree.
    /// </summary>
    /// <param name="e">The entity to detach.</param>
    /// <returns>The entity's detached move component.</returns>
    component::move detach(entity e);

    /// <summary>
    /// Retrieves the move component of an entity.
    /// </summary>
    /// <param name="e">The entity whose component to retrieve.</param>
    /// <returns>The entity's move component.</returns>
    const component::move& get(entity e) const;

private:
    // Internal structs
    struct node { component::move move; };
    struct treenode: public node {
        vec2 delta_v;
        double mass = 0.0;
        entity entity = null_entity;
        uint16_t l2_begin = 0;
        uint16_t l2_end = 0;
    };
    struct leafnode: public node {
        entity entity = null_entity;
        uint16_t anchor_index = 0;
    };
    
    // Tree representation
    uint16_t _l1_end;
    uint16_t _l2_end;
    std::array<treenode, SYSTEM_KEPLER_BODY_CAP> _tree;
    std::array<double, SYSTEM_KEPLER_BODY_CAP> _hill_spheres;
    std::unordered_map<entity, uint16_t> _tree_etoi;

    // Leaf representation
    std::vector<leafnode> _leaves;
    std::unordered_map<entity, size_t> _leaf_etoi;
};

#endif
