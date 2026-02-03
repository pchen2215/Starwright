#include "all_procedures.h"
#include "common/math/math.h"
#include "common/math/physics.h"

/// <summary>
/// Runs the orbit procedure on a range of the data vector.
/// </summary>
/// <param name="data">The data vector.</param>
/// <param name="begin">The starting index of the range to process (inclusive).</param>
/// <param name="end">The ending index of the range to process (exclusive).</param>
static void process_range(std::vector<ctx::kmove>& data, size_t begin, size_t end) {
    assert(begin <= end && end <= data.size());

    // Run through the range
    for (size_t i = begin; i < end;) {
        ctx::kmove& star_data = data[i];

        // Process first-level children
        i++;
        for (size_t j = 0; j < star_data.num_satellites; j++) {
            ctx::kmove& planet_data = data[i];

            // Find distance
            ez::vec2d offset = planet_data.move.position - star_data.move.position;
            double dist = ez::magnitude(offset);

            // Calculate delta-v from gravity
            double grav = phys::gravity_em_au(star_data.mass, dist);
            grav *= -math::pow(MOVE_INTERVAL, 2) / dist;
            planet_data.delta_v = offset * grav;
            planet_data.move.velocity += planet_data.delta_v;

            // Process second-level children
            i++;
            for (size_t k = 0; k < planet_data.num_satellites; k++, i++) {
                ctx::kmove& moon_data = data[i];

                // Find distance
                offset = moon_data.move.position - planet_data.move.position;
                dist = ez::magnitude(offset);

                // Calculate delta-v from gravity
                grav = phys::gravity_em_au(planet_data.mass, dist);
                grav *= -math::pow(MOVE_INTERVAL, 2) / dist;
                moon_data.delta_v = planet_data.delta_v + offset * grav;
                moon_data.move.velocity += moon_data.delta_v;
                moon_data.move.apply();
            }

            // Finalize planet position
            planet_data.move.apply();
        }
    }
}

void ctxproc::orbit_procedure(ctx::MoveStorage& storage, ez::thread_pool* tp) {
    std::vector<ctx::kmove>& data = storage._kmove_data;
    if (tp == nullptr) {
        process_range(data, 0, data.size());
    } else {

        /* TODO: use ezlib parallelization */

        // Load data
        const std::vector<size_t>& chunks = storage._kmove_chunks;
        assert(data.size() == chunks.back());

        // Determine job size
        size_t num_jobs = tp->num_workers() * 8;
        size_t job_size = chunks.size() / num_jobs;

        // Assign jobs to thread pool
        size_t begin = 0;
        size_t end = 0;
        if (job_size > 0) for (size_t i = 0; i < num_jobs - 1; i++) {
            begin = end;
            end = chunks[(i + 1) * job_size];
            tp->enqueue_task(process_range, &data, begin, end);
        }
        tp->enqueue_task(process_range, &data, end, chunks.back());
        tp->work_wait();
    }
}
