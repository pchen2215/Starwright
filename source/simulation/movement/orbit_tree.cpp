#include "orbit_tree.h"
#include "../gravity/gravity.h"
#include "game/defines.h"
#include <future>

OrbitTree::OrbitTree(ComponentList<component::move>& move_list, entity root, 
                     const component::move& move, float mass):
    _move_list(move_list), _root_entity(root) { 
    _tree[0].push_back(treenode(move, vec2(), mass, 0, 0));
}

const component::move& OrbitTree::get_root() const { return _tree[0][0].move; }

void OrbitTree::add_leaf(entity l, entity a) {
    assert(!_leaves[0].contains(l) && !_leaves[1].contains(l) && !_leaves[2].contains(l)
           && "Adding duplicate leaf node entity to OrbitTree");
    assert(_move_list.contains(l) && "Leaf node entity not contained in move list");
    uint32_t move_index = _move_list.index(l);
    if (_root_entity == a) {
        _leaves[0].emplace(l, { move_index });
    } else if (_etoi[0].contains(a)) {
        _leaves[1].emplace(l, { move_index, _etoi[0][a] });
    } else _leaves[2].emplace(l, { move_index, _etoi[1][a] });
}

void OrbitTree::remove_leaf(entity l) { for (int i = 0; i < 3; i++) { _leaves[i].erase(l); } }
void OrbitTree::clear_leaves() { for (int i = 0; i < 3; i++) { _leaves[i].clear(); } }

void OrbitTree::process() {
    // Process tree delta-v
    const treenode& root = _tree[0][0];
    for (treenode& l1_node: _tree[1]) {
        // Find distance from root
        vec2 offset = l1_node.move.position - root.move.position;
        double dist = offset.magnitude();

        // Calculate acceleration due to gravity
        double accel = gravity::compute_acceleration_astronomical(root.mass, dist);
        accel *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL; // adjust to movement interval

        // Apply delta-v
        l1_node.delta_v = offset * (accel / dist);
        l1_node.move.velocity += l1_node.delta_v;

        // Process l2 nodes associated with current l1 node
        for (int16_t i = l1_node.l2_begin; i < l1_node.l2_end; i++) {
            treenode& l2_node = _tree[2][i];

            // Find distance from l1 anchor
            vec2 offset = l2_node.move.position - l1_node.move.position;
            double dist = offset.magnitude();

            // Calculate acceleration due to gravity
            double accel = gravity::compute_acceleration_astronomical(l1_node.mass, dist);
            accel *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL; // adjust to movement interval

            // Apply delta-v
            l2_node.delta_v = l1_node.delta_v + offset * (accel / dist);
            l2_node.move.velocity += l2_node.delta_v;
        }
    }

    // Process leaves
    for (int i = 0; i < 3; i++) {
        /// TODO: 
        /// update delta-v for all l3 nodes
        /// change which object an entity is orbiting if
        /// it leaves/enters a gravitional field
    }

    // Update l1 and l2 entity positions
    for (treenode& node: _tree[1]) { node.move.position += node.move.velocity; }
    for (treenode& node: _tree[2]) { node.move.position += node.move.velocity; }
}
