#include "move_node.h"

#include "utils/gravity.h"

MoveNode::MoveNode(): _l0_end(0), _l1_end(0), _l2_end(0) {
    static ID next = 0;
    constexpr double STAR_MASS = 332946.0;
    ID star = next++;
    _data.emplace_back(vec2(), vec2());
    _kepler_data[0] = { vec2(), STAR_MASS, 1, 8 };
    _to_id.push_back(star);

    constexpr int PLANETS = 8;
    constexpr double PLANET_MASS = 1.0;
    constexpr double PLANET_DIST = 1.0;
    double planet_velocity = MOVEMENT_INTERVAL * gravity::init_velocity(STAR_MASS, PLANET_DIST);

    for (int i = 0; i < PLANETS; i++) {
        ID planet = next++;
        _data.emplace_back(vec2{ PLANET_DIST, 0 }, vec2{ 0, planet_velocity });
        _kepler_data[1 + i] = { vec2(), PLANET_MASS };
        _to_id.push_back(planet);
    }

    constexpr int MOONS = 18;
    constexpr double MOON_DIST = PLANET_DIST + (384400 * units::KM_TO_AU);
    double moon_velocity = MOVEMENT_INTERVAL * gravity::init_velocity(PLANET_MASS, MOON_DIST - PLANET_DIST);
    moon_velocity += planet_velocity;

    for (int i = 0; i < 18; i++) {
        ID moon = next++;
        _data.emplace_back(vec2{ MOON_DIST, 0 }, vec2{ 0, moon_velocity });
        _kepler_data[1 + PLANETS + i] = { vec2(), 0 };
        _to_id.push_back(moon);
    }

    _l0_end = 1;
    _l1_end = 9;
    _l2_end = _l1_end + MOONS;

    _kepler_data[3].children_begin = _l1_end;
    _kepler_data[3].children_end = _kepler_data[3].children_begin + 1;

    _kepler_data[5].children_begin = _l1_end + 1;
    _kepler_data[5].children_end = _kepler_data[5].children_end + 4;

    _kepler_data[6].children_begin = _l1_end + 1 + 4;
    _kepler_data[6].children_end = _kepler_data[6].children_end + 7;

    _kepler_data[7].children_begin = _l1_end + 1 + 4 + 7;
    _kepler_data[7].children_end = _kepler_data[7].children_end + 5;

    _kepler_data[8].children_begin = _l1_end + 1 + 4 + 7 + 5;
    _kepler_data[8].children_end = _kepler_data[8].children_end + 1;
    assert(_l1_end + 1 + 4 + 7 + 5 + 1 == _l2_end);
    assert(_data.size() == 1 + PLANETS + MOONS);
}

void MoveNode::process() {
    // Update kepler body delta-v
    for (uint16_t i = 0; i < _l0_end; i++) {
        const kepler_data& l0 = _kepler_data[i];
        const component::move& l0_move = _data[i];

        // Update children of l0 subnode
        for (uint16_t j = l0.children_begin; j < l0.children_end; j++) {
            kepler_data& l1 = _kepler_data[j];
            component::move& l1_move = _data[j];

            // Find distance from parent
            vec2 offset = l1_move.position - l0_move.position;
            double dist = offset.magnitude();

            // Calculate delta-v due to gravity
            double grav = gravity::acceleration_space(l0.mass, dist);
            grav *= -(MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist);
            l1.delta_v = offset * grav;
            l1_move.velocity += l1.delta_v;

            // Update children of l1 subnode
            for (uint16_t k = l1.children_begin; k < l1.children_end; k++) {
                kepler_data& l2 = _kepler_data[k];
                component::move& l2_move = _data[k];

                // Find distance from parent
                vec2 offset = l2_move.position - l1_move.position;
                double dist = offset.magnitude();

                // Calculate delta-v due to gravity
                double grav = gravity::acceleration_space(l1.mass, dist);
                grav *= -(MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist);
                l2.delta_v = l1.delta_v + offset * grav;
                l2_move.velocity += l2.delta_v;
            }
        }
    }

    // Apply velocity to position
    for (component::move& move: _data) { move.position += move.velocity; }
}

component::move& MoveNode::operator[](index_t i) { return _data[i]; }
const component::move& MoveNode::operator[](index_t i) const { return _data[i]; }
