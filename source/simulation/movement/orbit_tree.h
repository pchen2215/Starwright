#ifndef __ORBIT_TREE_H
#define __ORBIT_TREE_H

#include "entity/entity.h"
#include "component/move.h"
#include "component/component_list.h"
#include "utils/vec2.h"

class OrbitTree {
public:
    OrbitTree() = delete;

    /// <summary>
    /// Value constructor.
    /// </summary>
    /// <param name="move_list">The list of independent move components in the 
    /// simulation.</param>
    /// <param name="root">The root entity.</param>
    /// <param name="move">The move component data of the root entity.</param>
    /// <param name="mass">The mass of the root entity.</param>
    OrbitTree(ComponentList<component::move>& move_list, entity root, 
              const component::move& move, float mass);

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
    const component::move& get_root() const;

    /// <summary>
    /// Retrieves the move component of a tree node entity.
    /// </summary>
    /// <typeparam name="L">The level of the tree to retrieve from.</typeparam>
    /// <param name="e">The entity whose move component to retrieve.</param>
    /// <returns>A const reference to the entity's move component.</returns>
    template <int L>
    const component::move& get(entity e) const { 
        return _tree[L][_etoi.at(L - 1).at(e)].move;
    }

    /// <summary>
    /// Adds an entity to the OrbitTree at the specified level.
    /// </summary>
    /// <typeparam name="L">The level of the tree to add at.</typeparam>
    /// <param name="e">The entity to add.</param>
    /// <param name="move">The move component data of the entity.</param>
    /// <param name="mass">The mass of the entity.</param>
    template <int L>
    void add(entity e, const component::move& move, float mass) {
        static_assert(L == 1 || L == 2);
        assert(!_etoi[0].contains(e) && !_etoi[1].contains(e) 
               && "Adding duplicate entity to tree");
        _etoi[L - 1][e] = _tree[L].size();
        _tree[L].push_back(treenode(move, vec2(), mass, 
                           _tree[2].size(), _tree[2].size()));
        if constexpr (L == 2) { _tree[1].back().l2_end++; }
    }

    /// <summary>
    /// Adds a leaf node entity to the OrbitTree.
    /// </summary>
    /// <param name="l">The entity to add.</param>
    /// <param name="a">The entity to orbit.</param>
    void add_leaf(entity l, entity a);

    /// <summary>
    /// Removes a leaf node entity from the OrbitTree.
    /// </summary>
    /// <param name="l">The entity to remove.</param>
    void remove_leaf(entity l);

    /// <summary>
    /// Removes all leaf node entities from the OrbitTree.
    /// </summary>
    void clear_leaves();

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
    ComponentList<component::move>& _move_list;

    // Internal structs
    struct treenode {
        component::move move;
        vec2 delta_v;
        float mass = 0.0;
        uint16_t l2_begin = 0;
        uint16_t l2_end = 0;
    };
    struct leafnode {
        uint32_t move_index = 0; // index of the move component in the move system
        uint32_t anchor_index = 0;
    };

    // Tree representation
    entity _root_entity;
    std::array<std::vector<treenode>, 3> _tree;
    std::array<std::unordered_map<entity, uint16_t>, 2> _etoi;

    // Leaf nodes representation
    std::array<ComponentList<leafnode>, 3> _leaves;
};

#endif
