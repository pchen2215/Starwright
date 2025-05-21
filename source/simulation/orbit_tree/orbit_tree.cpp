#include "orbit_tree.h"
#include "../gravity/gravity.h"
#include "game/defines.h"
#include <future>

OrbitTree::OrbitTree(entity root, const component::move& move, float mass):
    _root(move, mass), _root_entity(root) { }

const component::move& OrbitTree::get_l0() const {
    return _root.move;
}

const component::move& OrbitTree::get_l1(entity e) const {
    return _l1[_l1_entities.at(e)].move;
}

const component::move& OrbitTree::get_l2(entity e) const {
    return _l2[_l2_entities.at(e)].move;
}

void OrbitTree::add_l1(entity e, const component::move& move, float mass) {
    _l1_entities[e] = _l1.size();
    _l1.emplace_back(move, vec2(), mass, _l2.size(), _l2.size());
}

void OrbitTree::add_l2(entity e, const component::move& move, float mass) {
    _l1.back().l2_end++;
    _l2_entities[e] = _l2.size();
    _l2.emplace_back(move, vec2(), mass);
}

void OrbitTree::process() {
    // Process l1 nodes
    for (l1_node& l1_node : _l1) {
        // Find distance from root
        vec2 offset = l1_node.move.position - _root.move.position;
        double dist = offset.magnitude();

        // Calculate acceleration due to gravity
        double accel = gravity::compute_acceleration_astronomical(_root.mass, dist);
        accel *= -(MOVEMENT_INTERVAL * MOVEMENT_INTERVAL); // adjust to movement interval

        // Apply delta-v
        l1_node.delta_v = offset * (accel / dist);
        l1_node.move.velocity += l1_node.delta_v;

        // Process l2 nodes associated with current l1 node
        for (int16_t i = l1_node.l2_begin; i < l1_node.l2_end; i++) {
            l2_node& l2_node = _l2[i];

            // Find distance from l1 anchor
            vec2 offset = l2_node.move.position - l1_node.move.position;
            double dist = offset.magnitude();

            // Calculate acceleration due to gravity
            double accel = gravity::compute_acceleration_astronomical(l1_node.mass, dist);
            accel *= -(MOVEMENT_INTERVAL * MOVEMENT_INTERVAL); // adjust to movement interval

            // Apply delta-v
            l2_node.delta_v = offset * (accel / dist);
            l2_node.move.velocity += l1_node.delta_v;
            l2_node.move.velocity += l2_node.delta_v;
            l2_node.move.position += l2_node.move.velocity;
        }
        l1_node.move.position += l1_node.move.velocity;
    }
}

static void aps(std::vector<OrbitTree>& trees, size_t begin, size_t end) {
    for (; begin < end; begin++) {
        trees[begin].process();
    }
}

void async_process(std::vector<OrbitTree>& trees) {
    constexpr int NUM_THREADS = 16;
    std::array<std::future<void>, NUM_THREADS - 1> futures;
    size_t chunk = trees.size() / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS - 1; i++) {
        futures[i] = std::async(std::launch::async, aps, std::ref(trees), i * chunk, (i + 1) * chunk);
    }
    aps(trees, (NUM_THREADS - 1) * chunk, trees.size());
    for (int i = 0; i < NUM_THREADS - 1; i++) {
        futures[i].wait();
    }
}
