#include "orbit_node.h"
#include "utils/gravity.h"

OrbitNode::OrbitNode(): _id(id::null), _foci_end(0), _planets_end(0), _moons_end(0) { }

void OrbitNode::process() {
    for (index_t i = 0; i < _foci_end; i++) {
        const foci_data& focus = _foci[i];

        // Update planets orbiting current focus
        for (index_t j = focus.children_begin; j < focus.children_end; j++) {
            body_data& planet = _data[j];

            // Find distance
            vec2 offset = planet.move.position - focus.position;
            double dist = offset.magnitude();

            // Calculate delta-v due to gravity
            double grav = gravity::acceleration_space(focus.mass, dist);
            grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
            planet.delta_v = offset * grav;
            planet.move.velocity += planet.delta_v;

            // Update moons orbiting current planet
            for (index_t k = planet.children_begin; k < planet.children_end; k++) {
                body_data& moon = _data[k];

                // Find distance
                vec2 offset = moon.move.position - planet.move.position;
                double dist = offset.magnitude();

                // Calculate delta-v due to gravity
                double grav = gravity::acceleration_space(planet.mass, dist);
                grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
                moon.delta_v = planet.delta_v + offset * grav;
                moon.move.velocity += moon.delta_v;
                // Set new moon position
                moon.move.position += moon.move.velocity;
            }

            // Set new planet position
            planet.move.position += planet.move.velocity;
        }
    }
}

component::move& OrbitNode::component() { return _component; }
const component::move& OrbitNode::component() const { return _component; }

void OrbitNode::set_component(const component::move& move) {
    assert(move.velocity == vec2());
    _component = move;
}

moveID OrbitNode::id() const { return _id; }
void OrbitNode::set_id(moveID id) { _id = id; }
void OrbitNode::allocate(int planets, int moons) { _data.resize(planets + moons); }

OrbitNode::index_t OrbitNode::set_focus(const vec2& pos, float mass) {
    assert(_foci_end != ORBIT_NODE_FOCI_LIMIT);
    assert(mass > 0.0f);

    // Set next unset focus
    _foci[_foci_end].position = pos;
    _foci[_foci_end].mass = mass;
    return _foci_end++;
}

OrbitNode::index_t OrbitNode::set_planet(index_t focus, const component::move& move,
                                         float mass) {
    for (index_t i = 0; i < _data.size(); i++) { assert(_data[i].children_begin == null); }
    assert(_planets_end != _data.size());
    assert(_moons_end == _planets_end);
    assert(mass > 0.0f);

    // Set next unset planet
    _data[_planets_end].move = move;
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

OrbitNode::index_t OrbitNode::set_moon(index_t planet, const component::move& move) {
    assert(_planets_end != 0);
    assert(_planets_end != _data.size());
    assert(_moons_end != _data.size());
    body_data& parent = _data[planet];

    // Set next unset moon
    _data[_moons_end].move = move;
    _data[_moons_end].mass = 0.0f;

    // Update planet to include moon as child
    if (parent.children_begin == null) {
        parent.children_begin = _moons_end;
        parent.children_end = _moons_end + 1;
    } else parent.children_end++;
    return _moons_end++;
}

const vec2& OrbitNode::get_delta_v(index_t i) const { return _data[i].delta_v; }
component::move& OrbitNode::operator[](index_t i) { return _data[i].move; }
const component::move& OrbitNode::operator[](index_t i) const { return _data[i].move; }
