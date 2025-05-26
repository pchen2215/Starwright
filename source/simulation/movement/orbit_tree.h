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
    OrbitTree(entity root, const component::move& move, double mass);

    /// <summary>
    /// Processes movement due to gravity for all entities handled by the OrbitTree.
    /// Static nodes (planets, moons) will have position updated.
    /// Dynamic nodes (artifical satellites) will only have delta-v updated.
    /// </summary>
    void process();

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
    /// <param name="l1">The entity to add.</param>
    /// <param name="move">The move component data of the entity.</param>
    /// <param name="mass">The mass of the entity.</param>
    void add_l1(entity l1, const component::move& move, double mass);

    /// <summary>
    /// Adds a level 2 entity to the OrbitTree. 
    /// The entity's anchor will be the most recently-added l1 entity.
    /// </summary>
    /// <param name="l2">The entity to add.</param>
    /// <param name="move">The move component data of the entity.</param>
    /// <param name="mass">The mass of the entity.</param>
    void add_l2(entity l2, const component::move& move, double mass);

    /// <summary>
    /// Adds a level 3 entity to the OrbitTree.
    /// </summary>
    /// <param name="l3">The entity to add.</param>
    /// <param name="a">The entity to orbit.</param>
    /// <param name="move_index">The index of the entity's
    /// move component in the move system.</param>
    void add_l3(entity l3, entity a, uint32_t move_index);

    /// <summary>
    /// Removes a level 3 entity from the OrbitTree.
    /// </summary>
    /// <param name="l3">The entity to remove.</param>
    void remove_l3(entity l3);

    /// <summary>
    /// Removes all level 3 entities from the OrbitTree.
    /// </summary>
    void clear_l3();

    /// 
    /// TODO:
    ///
    /// There has to be some way to apply updates to impermanent orbits, too.
    /// We will call these "dynamic orbits" as opposed to "static orbits", since
    /// planets and moons are so massive that the simulation will not consider the
    /// ability of anything besides gravity to move them.
    /// Currently, only permanent orbits are modeled in the OrbitTree.
    /// The simulation will never allow planets and moons, for example, to stop
    /// orbiting something. Hence, we can be picky and expensive while adding
    /// these objects to the tree. We can make sure the data is organized in a
    /// way that makes it easy to update everything.
    /// 
    /// However, ships and stations will frequently start orbiting and stop orbiting
    /// a body. So insertion and deletion of ships to the OrbitTree needs to be fast.
    /// Processing the ships must also be fast because there will be more ships than
    /// planets, usually. And careful consideration must be given to how the ships'
    /// move components are stored, since there will be things beside the orbital
    /// system that change their velocity and position.
    /// 
    
private:
    // Internal structs
    struct treenode {
        component::move move;
        vec2 delta_v;
        double mass = 0.0;
    };
    struct treenode_base: public treenode {
        uint16_t l2_begin = 0;
        uint16_t l2_end = 0;
    };
    struct leafnode {
        uint32_t move_index = 0; // index of the move component in the move system
        uint16_t anchor_level = 0; // level of the anchor entity in the orbit tree
        uint16_t anchor_index = 0; // index of the anchor entity in the orbit tree
    };

    // Tree representation
    treenode _root;
    entity _root_entity;
    std::vector<treenode_base> _l1;
    std::vector<treenode> _l2;
    std::unordered_map<entity, uint16_t> _l1_entities;
    std::unordered_map<entity, uint16_t> _l2_entities;
    
    // Tree leaves representation
    std::vector<leafnode> _l3;
    std::unordered_map<entity, size_t> _l3_etoi; // entity to index
    std::vector<entity> _l3_itoe; // index to entity
};

#endif
