#include "orbit_node.h"
#include "common/math/physics.h"

OrbitNode::OrbitNode(const vec2& pos):
    _state(pos), _stars_end(0), _planets_end(0), _mass(0) { }

void OrbitNode::process() {
    // Update all planets
    for (idx_t i = _stars_end; i < _planets_end; i++) {
        body_data& planet = _data[i];

        // Find distance
        vec2 offset = planet.state.position - _state.position;
        double dist = offset.magnitude();

        // Calculate delta-v due to gravity
        double grav = physics::space_gravitation(_mass, dist);
        grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
        planet.delta_v = offset * grav;
        planet.state.velocity += planet.delta_v;

        // Update all moons orbiting current planet
        for (idx_t j = planet.children_begin; j < planet.children_end; j++) {
            body_data& moon = _data[j];

            // Find distance
            offset = moon.state.position - planet.state.position;
            dist = offset.magnitude();

            // Calculate delta-v due to gravity
            grav = physics::space_gravitation(planet.mass, dist);
            grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
            moon.delta_v = planet.delta_v + offset * grav;
            moon.state.velocity += moon.delta_v;
            // Set new moon position
            moon.state.position += moon.state.velocity;
        }

        // Set new planet position
        planet.state.position += planet.state.velocity;
    }
}

const move_state& OrbitNode::state() const { return _state; }

OrbitNode::idx_t OrbitNode::add_star(const vec2& pos, float mass) {
    // Create star
    _data.emplace_back();
    body_data& star = _data.back();
    star.state.position = pos;
    star.mass = mass;
    _mass += star.mass;

    // Increment counters and return
    _planets_end++;
    return _stars_end++;
}

OrbitNode::idx_t OrbitNode::add_planet(const vec2& pos, const vec2& vel, float mass) {
    // Create planet
    _data.emplace_back();
    body_data& planet = _data.back();
    planet.state.position = pos;
    planet.state.velocity = vel;
    planet.mass = mass;

    // Increment counter and return
    return _planets_end++;
}

OrbitNode::idx_t OrbitNode::add_moon(idx_t planet, const vec2& pos, const vec2& vel, float mass) {
    // Create moon
    _data.emplace_back();
    body_data& moon = _data.back();
    moon.state.position = pos;
    moon.state.velocity = vel;
    moon.mass = mass;

    // Update children indices in focus
    body_data& parent = _data[planet];
    if (parent.children_begin == null) {
        parent.children_begin = _data.size() - 1;
        parent.children_end = _data.size();
    } else parent.children_end++;

    // Return
    return _data.size() - 1;
}

const vec2& OrbitNode::get_delta_v(idx_t idx) const { return _data[idx].delta_v; }
move_state& OrbitNode::operator[](idx_t idx) { return _data[idx].state; }
const move_state& OrbitNode::operator[](idx_t idx) const { return _data[idx].state; }
