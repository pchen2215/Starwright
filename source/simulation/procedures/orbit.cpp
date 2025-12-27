#include "all_procedures.h"
#include "common/math/math.h"
#include "common/math/physics.h"
#include "common/thread_pool/thread_pool.h"

/// <summary>
/// Runs the orbit procedure on a range of a component list.
/// </summary>
/// <param name="components">The components.</param>
/// <param name="begin">The starting index of the range to process (inclusive).</param>
/// <param name="end">The ending index of the range to process (exclusive).</param>
static void process_range(std::vector<cmp::orbit_move>& components,
                          size_t begin, size_t end) {
    assert(begin <= end && end <= components.size());

    // Run through the range
    for (size_t i = begin; i < end;) {
        cmp::orbit_move& star_cmp = components[i];

        // Process first-level children
        i++;
        for (size_t j = 0; j < star_cmp.num_satellites; j++) {
            cmp::orbit_move& planet_cmp = components[i];

            // Find distance
            vec2 offset = planet_cmp.move.position - star_cmp.move.position;
            double dist = offset.magnitude();

            // Calculate delta-v from gravity
            double grav = phys::gravity_em_au(star_cmp.mass, dist);
            grav *= -math::pow(MOVEMENT_INTERVAL, 2) / dist;
            planet_cmp.delta_v = offset * grav;
            planet_cmp.move.velocity += planet_cmp.delta_v;

            // Process second-level children
            i++;
            for (size_t k = 0; k < planet_cmp.num_satellites; k++, i++) {
                cmp::orbit_move& moon_cmp = components[i];

                // Find distance
                offset = moon_cmp.move.position - planet_cmp.move.position;
                dist = offset.magnitude();

                // Calculate delta-v from gravity
                grav = phys::gravity_em_au(planet_cmp.mass, dist);
                grav *= -math::pow(MOVEMENT_INTERVAL, 2) / dist;
                moon_cmp.delta_v = planet_cmp.delta_v + offset * grav;
                moon_cmp.move.velocity += moon_cmp.delta_v;
                moon_cmp.move.apply();
            }

            // Finalize planet position
            planet_cmp.move.apply();
        }
    }
}

void ctxproc::orbit_procedure(MoveContext& context) {
    // Load data
    std::vector<cmp::orbit_move>& components = context._orbit_components;
    const std::vector<size_t>& chunks = context._orbit_chunks;
    assert(components.size() == chunks.back());

    // Determine job size
    size_t num_jobs = thread_pool::worker_count() * 8;
    size_t job_size = chunks.size() / num_jobs;

    // Assign jobs to worker threads
    size_t begin = 0;
    size_t end = 0;
    if (job_size > 0) for (size_t i = 0; i < num_jobs - 1; i++) {
        begin = end;
        end = chunks[(i + 1) * job_size];
        thread_pool::queue_job(process_range, std::ref(components), begin, end);
    }

    // Process final job on main thread
    process_range(components, end, chunks.back());
    thread_pool::wait();
}
