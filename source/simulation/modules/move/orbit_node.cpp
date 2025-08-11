#include "orbit_node.h"
#include "utils/gravity.h"

OrbitNode::OrbitNode(): _id(id::null), _foci_end(0), _planets_end(0), _moons_end(0) { }

void OrbitNode::process() {
    for (idx_t i = 0; i < _foci_end; i++) {
        const foci_data& focus = _foci[i];

        // Update planets orbiting current focus
        for (idx_t j = focus.children_begin; j < focus.children_end; j++) {
            body_data& planet = _data[j];

            // Find distance
            vec2 offset = planet.state.position - focus.position;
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

move_state& OrbitNode::state() { return _state; }
const move_state& OrbitNode::state() const { return _state; }
void OrbitNode::set_position(const vec2& pos) { _state.position = pos; }
move_ID OrbitNode::id() const { return _id; }
void OrbitNode::set_id(move_ID id) { _id = id; }
void OrbitNode::allocate(int planets, int moons) { _data.resize(planets + moons); }

OrbitNode::idx_t OrbitNode::set_focus(const vec2& pos, float mass) {
    assert(_foci_end != ORBIT_NODE_FOCI_LIMIT);
    assert(mass > 0.0f);

    // Set next unset focus
    _foci[_foci_end].position = pos;
    _foci[_foci_end].mass = mass;
    return _foci_end++;
}

OrbitNode::idx_t OrbitNode::set_planet(idx_t focus, const move_state& state, float mass) {
    for (idx_t i = 0; i < _data.size(); i++) { assert(_data[i].children_begin == null); }
    assert(_planets_end != _data.size());
    assert(_moons_end == _planets_end);
    assert(mass > 0.0f);

    // Set next unset planet
    _data[_planets_end].state = state;
    _data[_planets_end].mass = mass;

    // Update focus to include planet as child
    if (_foci[focus].children_begin == null) {
        _foci[focus].children_begin = _planets_end;
        _foci[focus].children_end = _planets_end + 1;
    } else _foci[focus].children_end++;
    assert(_foci[focus].children_end - 1 == _planets_end);
    _moons_end++;
    return _planets_end++;
}

OrbitNode::idx_t OrbitNode::set_moon(idx_t planet, const move_state& state) {
    assert(_planets_end != 0);
    assert(_planets_end != _data.size());
    assert(_moons_end != _data.size());
    body_data& parent = _data[planet];

    // Set next unset moon
    _data[_moons_end].state = state;
    _data[_moons_end].mass = 0.0f;

    // Update planet to include moon as child
    if (parent.children_begin == null) {
        parent.children_begin = _moons_end;
        parent.children_end = _moons_end + 1;
    } else parent.children_end++;
    return _moons_end++;
}

const vec2& OrbitNode::get_delta_v(idx_t idx) const { return _data[idx].delta_v; }
move_state& OrbitNode::operator[](idx_t idx) { return _data[idx].state; }
const move_state& OrbitNode::operator[](idx_t idx) const { return _data[idx].state; }
