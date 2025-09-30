#include "movement.h"
#include "common/math/physics.h"

void proc::orbit_procedure(std::vector<comp::orbit_state>& states,
                           size_t begin, size_t end) {
    // Run through the range
    for (size_t i = begin; i < end;) {
        comp::orbit_state& star_state = states[i];

        // Process first-level children
        i++;
        for (size_t j = 0; j < star_state.num_satellites; j++) {
            comp::orbit_state& planet_state = states[i];

            // Find distance
            vec2 offset = planet_state.move.position - star_state.move.position;
            double dist = offset.magnitude();

            // Calculate delta-v due to gravity
            double grav = physics::space_gravitation(star_state.mass, dist);
            grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
            planet_state.delta_v = offset * grav;
            planet_state.move.velocity += planet_state.delta_v;

            // Process second-level children
            i++;
            for (size_t k = 0; k < planet_state.num_satellites; k++, i++) {
                comp::orbit_state& moon_state = states[i];

                // Find distance
                offset = moon_state.move.position - planet_state.move.position;
                dist = offset.magnitude();

                // Calculate delta-v due to gravity
                grav = physics::space_gravitation(planet_state.mass, dist);
                grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
                moon_state.delta_v = planet_state.delta_v + offset * grav;
                moon_state.move.velocity += moon_state.delta_v;
                moon_state.move.position += moon_state.move.velocity;
            }

            // Finalize planet position
            planet_state.move.position += planet_state.move.velocity;
        }

    }
}

void proc::orbit_procedure(std::vector<comp::move_state>& move_states,
                           std::vector<comp::orbit_state2>& orbit_states,
                           size_t begin, size_t end) {
    // Run through the range
    for (size_t i = begin; i < end;) {
        comp::move_state& star_state_m = move_states[i];
        comp::orbit_state2& star_state_o = orbit_states[i];

        // Process first-level children
        i++;
        for (size_t j = 0; j < star_state_o.num_satellites; j++) {
            comp::move_state& planet_state_m = move_states[i];
            comp::orbit_state2& planet_state_o = orbit_states[i];

            // Find distance
            vec2 offset = planet_state_m.position - star_state_m.position;
            double dist = offset.magnitude();

            // Calculate delta-v due to gravity
            double grav = physics::space_gravitation(star_state_o.mass, dist);
            grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
            planet_state_o.delta_v = offset * grav;
            planet_state_m.velocity += planet_state_o.delta_v;

            // Process second-level children
            i++;
            for (size_t k = 0; k < planet_state_o.num_satellites; k++, i++) {
                comp::move_state& moon_state_m = move_states[i];
                comp::orbit_state2& moon_state_o = orbit_states[i];

                // Find distance
                offset = moon_state_m.position - planet_state_m.position;
                dist = offset.magnitude();

                // Calculate delta-v due to gravity
                grav = physics::space_gravitation(planet_state_o.mass, dist);
                grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
                moon_state_o.delta_v = planet_state_o.delta_v + offset * grav;
                moon_state_m.velocity += moon_state_o.delta_v;
                moon_state_m.position += moon_state_m.velocity;
            }

            // Finalize planet position
            planet_state_m.position += planet_state_m.velocity;
        }

    }
}
