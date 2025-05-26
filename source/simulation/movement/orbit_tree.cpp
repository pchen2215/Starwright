#include "orbit_tree.h"
#include "../gravity/gravity.h"
#include "game/defines.h"
#include <future>

OrbitTree::OrbitTree(entity root, const component::move& move, double mass):
    _root(move, vec2(), mass), _root_entity(root) { }

const component::move& OrbitTree::get_l0() const { return _root.move; }

const component::move& OrbitTree::get_l1(entity e) const {
    assert(_l1_entities.contains(e) && "Entity not contained in OrbitTree");
    return _l1[_l1_entities.at(e)].move;
}

const component::move& OrbitTree::get_l2(entity e) const {
    assert(_l2_entities.contains(e) && "Entity not contained in OrbitTree");
    return _l2[_l2_entities.at(e)].move;
}

void OrbitTree::add_l1(entity l1, const component::move& move, double mass) {
    assert(!_l1_entities.contains(l1) && "Adding duplicate l1 entity to OrbitTree");
    _l1_entities[l1] = _l1.size();
    _l1.emplace_back(treenode{ component::move{ move}, vec2{ }, mass },
                     (uint16_t)_l2.size(), (uint16_t)_l2.size());
}

void OrbitTree::add_l2(entity l2, const component::move& move, double mass) {
    assert(!_l2_entities.contains(l2) && "Adding duplicate l2 entity to OrbitTree");
    _l1.back().l2_end++;
    _l2_entities[l2] = _l2.size();
    _l2.emplace_back(component::move{ move }, vec2{ }, mass);
}

void OrbitTree::add_l3(entity l3, entity a, uint32_t move_index) {
    assert(!_l3_etoi.contains(l3) && "Adding duplicate l3 entity to OrbitTree");
    assert(_root_entity == a || _l1_entities.contains(a) || _l2_entities.contains(a)
           && "Anchor entity not contained in OrbitTree");
    _l3_etoi[l3] = _l3.size();
    _l3_itoe[_l3.size()] = l3;
    uint16_t level = _root_entity == a ? 0 : (_l1_entities.contains(a) ? 1 : 2);
    uint16_t index = level ? 0 : (1 ? _l1_entities[a] : _l2_entities[a]);
    _l3.emplace_back(move_index, level, index);
}

void OrbitTree::remove_l3(entity l3) {
    /// TODO: make sure this function works correctly
    /// cases to test:
    /// - remove back element
    /// - remove first element
    /// - remove only element
    /// - remove middle element
    assert(_l3_etoi.contains(l3) && "l3 entity is not contained in OrbitTree");
    if (_l3.size() == 1) {
        _l3.clear();
        _l3_etoi.clear();
        _l3_itoe.clear();
    } else {
        size_t i = _l3_etoi[l3];
        entity back = _l3_itoe.back();
        // Swap-and-pop removal
        _l3[i] = _l3.back();
        _l3.pop_back();
        // Update maps
        _l3_itoe[i] = back;
        _l3_itoe.pop_back();
        _l3_etoi.erase(l3);
        _l3_etoi[back] = i;
    }
}

void OrbitTree::clear_l3() {
    _l3.clear();
    _l3_etoi.clear();
    _l3_itoe.clear();
}

void OrbitTree::process() {
    // Process tree delta-v
    for (treenode_base& l1_node: _l1) {
        // Find distance from root
        vec2 offset = l1_node.move.position - _root.move.position;
        double dist = offset.magnitude();

        // Calculate acceleration due to gravity
        double accel = gravity::compute_acceleration_astronomical(_root.mass, dist);
        accel *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL; // adjust to movement interval

        // Apply delta-v
        l1_node.delta_v = offset * (accel / dist);
        l1_node.move.velocity += l1_node.delta_v;

        // Process l2 nodes associated with current l1 node
        for (int16_t i = l1_node.l2_begin; i < l1_node.l2_end; i++) {
            treenode& l2_node = _l2[i];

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
    for (size_t i = 0; i < _l3.size(); i++) {
        /// TODO: 
        /// update delta-v for all l3 nodes
        /// change which object an entity is orbiting if
        /// it leaves/enters a gravitional field
    }

    // Update l1 and l2 entity positions
    for (treenode& node: _l1) { node.move.position += node.move.velocity; }
    for (treenode& node: _l2) { node.move.position += node.move.velocity; }
}
