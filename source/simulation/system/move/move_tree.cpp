#include "move_tree.h"
#include "utils/gravity.h"
#include "game/defines.h"

MoveTree::MoveTree() {
    static entity next = 0;
    constexpr double star_mass = 332946.0;
    entity star = next++;
    _tree[0] = { component::move(), vec2(), star_mass, star, 0, 0 };
    _tree_etoi[star] = 0;

    constexpr int planets = 8;
    constexpr double planet_mass = 1.0;
    constexpr double planet_dist = 1.0;
    double planet_velocity = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(star_mass, planet_dist);

    for (int i = 0; i < planets; i++) {
        entity planet = next++;
        _tree[i + 1] = { component::move(vec2(planet_dist, 0), vec2(0, planet_velocity)), vec2(), planet_mass, planet, 0, 0 };
        _tree_etoi[planet] = i + 1;
    }

    constexpr int moons = 18;
    constexpr double moon_dist = planet_dist + (384400 * units::KM_TO_AU);
    double moon_velocity = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(planet_mass, moon_dist - planet_dist);
    moon_velocity += planet_velocity;

    for (int i = 0; i < 18; i++) {
        entity moon = next++;
        _tree[i + planets + 1] = { component::move(vec2(moon_dist, 0), vec2(0, moon_velocity)), vec2(), 1.0, moon, 0, 0 };
        _tree_etoi[moon] = i + planets + 1;
    }

    _l1_end = 9;
    _l2_end = _l1_end + moons;

    _tree[3].l2_begin = _l1_end;
    _tree[3].l2_end = _tree[3].l2_begin + 1;

    _tree[5].l2_begin = _l1_end + 1;
    _tree[5].l2_end = _tree[5].l2_end + 4;

    _tree[6].l2_begin = _l1_end + 1 + 4;
    _tree[6].l2_end = _tree[6].l2_end + 7;

    _tree[7].l2_begin = _l1_end + 1 + 4 + 7;
    _tree[7].l2_end = _tree[7].l2_end + 5;

    _tree[8].l2_begin = _l1_end + 1 + 4 + 7 + 5;
    _tree[8].l2_end = _tree[8].l2_end + 1;
    assert(_l1_end + 1 + 4 + 7 + 5 + 1 == _l2_end);
}

void MoveTree::attach(entity e, const component::move& move) {
    // Find which planet's hill sphere the entity is in
    uint16_t anchor_index = 0;
    for (uint16_t i = 1; i < _l1_end; i++) {
        double dist = vec2::distance(_tree[i].move.position, move.position);
        if (dist <= _hill_spheres[i]) { anchor_index = i; break; }
    }

    // If in a planet's hill sphere, check if entity is also in a moon's hill sphere
    if (anchor_index != 0) for (uint16_t i = _tree[i].l2_begin; i < _tree[i].l2_end; i++) {
        double dist = vec2::distance(_tree[i].move.position, move.position);
        if (dist <= _hill_spheres[i]) { anchor_index = i; break; }
    }

    // Attach entity to tree
    _leaf_etoi[e] = _leaves.size();
    leafnode node{ move, e, anchor_index };
    _leaves.push_back(node);
}

component::move MoveTree::detach(entity e) {
    assert(!_tree_etoi.contains(e) && "Cannot remove kepler body from MoveTree");
    size_t i = _leaf_etoi[e];
    component::move move = _leaves[i].move;

    // Swap-and-pop
    if (i != _leaves.size() - 1) {
        assert(e != _leaves.back().entity);
        _leaves[i] = _leaves.back();
        _leaf_etoi[_leaves[i].entity] = i;
    }
    _leaves.pop_back();
    _leaf_etoi.erase(e);

    // Return
    return move;
}

const component::move& MoveTree::get(entity e) const {
    auto it = _tree_etoi.find(e);
    if (it != _tree_etoi.cend()) {
        return _tree[it->second].move;
    } else return _leaves[_leaf_etoi.at(e)].move;
}

void MoveTree::process() {
    // Process treenode delta-v
    const treenode& root = _tree[0];
    for (uint16_t i = 1; i < _l1_end; i++) {
        treenode& l1_node = _tree[i];

        // Find distance from root
        vec2 offset = l1_node.move.position - root.move.position;
        double dist = offset.magnitude();

        // Calculate acceleration due to gravity
        double accel = gravity::acceleration_space(root.mass, dist);
        accel *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL; // adjust to movement interval

        // Apply delta-v
        l1_node.delta_v = offset * (accel / dist);
        l1_node.move.velocity += l1_node.delta_v;
       
        // Process l2 nodes associated with current l1 node
        for (uint16_t j = l1_node.l2_begin; j < l1_node.l2_end; j++) {
            treenode& l2_node = _tree[j];

            // Find distance from l1 anchor
            vec2 offset = l2_node.move.position - l1_node.move.position;
            double dist = offset.magnitude();

            // Calculate acceleration due to gravity
            double accel = gravity::acceleration_space(l1_node.mass, dist);
            accel *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL; // adjust to movement interval

            // Apply delta-v
            l2_node.delta_v = l1_node.delta_v + offset * (accel / dist);
            l2_node.move.position += l2_node.move.velocity += l2_node.delta_v;
        }
        l1_node.move.position += l1_node.move.velocity;
    }

    // Process leafnode delta-v

    // Update leafnode positions
    // for (uint16_t i = 1; i < _l2_end; i++) { _tree[i].move.position += _tree[i].move.velocity; }
    for (leafnode& leaf: _leaves) { leaf.move.position += leaf.move.velocity; }
}
