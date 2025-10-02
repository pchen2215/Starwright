#include "movement.h"
#include "common/async/async.h"
#include "common/math/physics.h"

/// <summary>
/// Processes a range of orbit states within a vector.
/// </summary>
/// <param name="states">A reference to a vector containing orbit_state objects to be processed.</param>
/// <param name="begin">The starting index of the range to process (inclusive).</param>
/// <param name="end">The ending index of the range to process (exclusive).</param>
void process_range(std::vector<comp::orbit_state>& states,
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

void proc::run_orbit_procedure(std::vector<comp::orbit_state>& states,
                               const std::vector<size_t>& chunks) {
    assert(states.size() == chunks.back());

    // Determine job size
    size_t num_workers = async::worker_count();
    size_t job_size = chunks.size() / num_workers;

    // Assign jobs to worker threads
    size_t begin = 0;
    size_t end = 0;
    for (size_t i = 0; i < num_workers - 1; i++) {
        begin = end;
        end = chunks[(i + 1) * job_size];
        auto job = [j = begin, k = end, &orbit_states = states]() mutable {
            process_range(orbit_states, j, k);
        };
        async::queue_job(job);
    }

    // Process final job on main thread
    process_range(states, end, chunks.back());
    async::wait();
}
