#include "orbit_node.h"
#include "utils/gravity.h"

OrbitNode::OrbitNode(const vec2& pos): _state(pos), _foci_end(0), _planets_end(0) { }

void OrbitNode::process() {
    for (idx_t i = 0; i < _foci_end; i++) {
        const body_data& focus = _data[i];

        // Update planets orbiting current focus
        for (idx_t j = focus.children_begin; j < focus.children_end; j++) {
            body_data& planet = _data[j];

            // Find distance
            vec2 offset = planet.state.position - focus.state.position;
            double dist = offset.magnitude();

            // Calculate delta-v due to gravity
            double grav = gravity::acceleration_space(focus.mass, dist);
            grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
            planet.delta_v = offset * grav;
            planet.state.velocity += planet.delta_v;

            // Update moons orbiting current planet
            for (idx_t k = planet.children_begin; k < planet.children_end; k++) {
                body_data& moon = _data[k];

                // Find distance
                vec2 offset = moon.state.position - planet.state.position;
                double dist = offset.magnitude();

                // Calculate delta-v due to gravity
                double grav = gravity::acceleration_space(planet.mass, dist);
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
}

const move_state& OrbitNode::state() const { return _state; }

OrbitNode::idx_t OrbitNode::add_focus(const vec2& pos, float mass) {
    // Create focus
    _data.emplace_back();
    body_data& focus = _data.back();
    focus.state.position = pos;
    focus.mass = mass;

    // Increment counters and return
    _planets_end++;
    return _foci_end++;
}

OrbitNode::idx_t OrbitNode::add_planet(idx_t focus, const vec2& pos, const vec2& vel, float mass) {
    // Create planet
    _data.emplace_back();
    body_data& planet = _data.back();
    planet.state.position = pos;
    planet.state.velocity = vel;
    planet.mass = mass;

    // Update children indices in focus
    body_data& parent = _data[focus];
    if (parent.children_begin == null) {
        parent.children_begin = _planets_end;
        parent.children_end = _planets_end + 1;
    } else parent.children_end++;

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

    // Increment counter and return
    return _data.size() - 1;
}

const vec2& OrbitNode::get_delta_v(idx_t idx) const { return _data[idx].delta_v; }
move_state& OrbitNode::operator[](idx_t idx) { return _data[idx].state; }
const move_state& OrbitNode::operator[](idx_t idx) const { return _data[idx].state; }
