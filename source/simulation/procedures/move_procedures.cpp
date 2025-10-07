#include "move_procedures.h"
#include "common/async/async.h"
#include "common/math/physics.h"

/// <summary>
/// Runs the orbit procedure on a range of a component list.
/// </summary>
/// <param name="components">The components.</param>
/// <param name="begin">The starting index of the range to process (inclusive).</param>
/// <param name="end">The ending index of the range to process (exclusive).</param>
static void orbit_procedure_in_range(std::vector<orbit_move_cmp>& components,
                                     size_t begin, size_t end);

void proc::run_move_procedure(move_ctx context) {
    // Load data
    ds::index_map<ID, move_cmp>& components = context.components;

    // Determine job size
    size_t num_jobs = async::worker_count() * 8;
    size_t job_size = components.capacity() / num_jobs;

    // Assign jobs to worker threads
    size_t begin = 0;
    size_t end = 0;
    if (job_size > 0) for (size_t i = 0; i < num_jobs - 1; i++) {
        begin = end;
        end = (i + 1) * job_size;
        auto job = [j = begin, k = end, &components]() mutable {
            for (; j < k; j++) if (components.valid(j)) { components[j].apply(); }
        };
        async::queue_job(job);
    }

    // Process final job on main thread
    for (; end < components.capacity(); end++) if (components.valid(end)) {
        components[end].apply();
    }
    async::wait();
}

void proc::run_orbit_procedure(orbit_ctx context) {
    // Load data
    std::vector<orbit_move_cmp>& components = context.components;
    const std::vector<size_t>& chunks = context.chunks;
    assert(components.size() == chunks.back());

    // Determine job size
    size_t num_jobs = async::worker_count() * 8;
    size_t job_size = chunks.size() / num_jobs;

    // Assign jobs to worker threads
    size_t begin = 0;
    size_t end = 0;
    if (job_size > 0) for (size_t i = 0; i < num_jobs - 1; i++) {
        begin = end;
        end = chunks[(i + 1) * job_size];
        auto job = [j = begin, k = end, &components]() mutable {
            orbit_procedure_in_range(components, j, k);
        };
        async::queue_job(job);
    }

    // Process final job on main thread
    orbit_procedure_in_range(components, end, chunks.back());
    async::wait();
}

void orbit_procedure_in_range(std::vector<orbit_move_cmp>& components,
                              size_t begin, size_t end) {
    assert(begin <= end && end <= components.size());

    // Run through the range
    for (size_t i = begin; i < end;) {
        orbit_move_cmp& star_cmp = components[i];

        // Process first-level children
        i++;
        for (size_t j = 0; j < star_cmp.num_satellites; j++) {
            orbit_move_cmp& planet_cmp = components[i];

            // Find distance
            vec2 offset = planet_cmp.move.position - star_cmp.move.position;
            double dist = offset.magnitude();

            // Calculate delta-v due to gravity
            double grav = physics::space_gravitation(star_cmp.mass, dist);
            grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
            planet_cmp.delta_v = offset * grav;
            planet_cmp.move.velocity += planet_cmp.delta_v;

            // Process second-level children
            i++;
            for (size_t k = 0; k < planet_cmp.num_satellites; k++, i++) {
                orbit_move_cmp& moon_cmp = components[i];

                // Find distance
                offset = moon_cmp.move.position - planet_cmp.move.position;
                dist = offset.magnitude();

                // Calculate delta-v due to gravity
                grav = physics::space_gravitation(planet_cmp.mass, dist);
                grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
                moon_cmp.delta_v = planet_cmp.delta_v + offset * grav;
                moon_cmp.move.velocity += moon_cmp.delta_v;
                moon_cmp.move.apply();
            }

            // Finalize planet position
            planet_cmp.move.apply();
        }
    }
}
