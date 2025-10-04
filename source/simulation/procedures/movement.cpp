#include "movement.h"
#include "common/async/async.h"
#include "common/math/physics.h"

/// <summary>
/// Runs the orbit procedure on a range of a component list.
/// </summary>
/// <param name="components">The components.</param>
/// <param name="context">The context.</param>
/// <param name="begin">The starting index of the range to process (inclusive).</param>
/// <param name="end">The ending index of the range to process (exclusive).</param>
static void process_range(std::vector<move_component>& components,
                          std::vector<ctx::orbit_context>& context,
                          size_t begin, size_t end) {
    assert(components.size() == context.size());
    assert(begin <= end && end <= components.size());

    // Run through the range
    for (size_t i = begin; i < end;) {
        move_component& star_cmp = components[i];
        ctx::orbit_context& star_ctx = context[i];

        // Process first-level children
        i++;
        for (size_t j = 0; j < star_ctx.num_satellites; j++) {
            move_component& planet_cmp = components[i];
            ctx::orbit_context& planet_ctx = context[i];

            // Find distance
            vec2 offset = planet_cmp.position - star_cmp.position;
            double dist = offset.magnitude();

            // Calculate delta-v due to gravity
            double grav = physics::space_gravitation(star_ctx.mass, dist);
            grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
            planet_ctx.delta_v = offset * grav;
            planet_cmp.velocity += planet_ctx.delta_v;

            // Process second-level children
            i++;
            for (size_t k = 0; k < planet_ctx.num_satellites; k++, i++) {
                move_component& moon_cmp = components[i];
                ctx::orbit_context& moon_ctx = context[i];

                // Find distance
                offset = moon_cmp.position - planet_cmp.position;
                dist = offset.magnitude();

                // Calculate delta-v due to gravity
                grav = physics::space_gravitation(planet_ctx.mass, dist);
                grav *= -MOVEMENT_INTERVAL * MOVEMENT_INTERVAL / dist;
                moon_ctx.delta_v = planet_ctx.delta_v + offset * grav;
                moon_cmp.velocity += moon_ctx.delta_v;
                moon_cmp.position += moon_cmp.velocity;
            }

            // Finalize planet position
            planet_cmp.position += planet_cmp.velocity;
        }
    }
}

void proc::run_orbit_procedure(std::vector<move_component>& components,
                               std::vector<ctx::orbit_context>& context,
                               const std::vector<size_t>& chunks) {
    assert(components.size() == context.size() && context.size() == chunks.back());

    // Determine job size
    size_t num_workers = async::worker_count();
    size_t job_size = chunks.size() / num_workers;

    // Assign jobs to worker threads
    size_t begin = 0;
    size_t end = 0;
    for (size_t i = 0; i < num_workers - 1; i++) {
        begin = end;
        end = chunks[(i + 1) * job_size];
        auto job = [j = begin, k = end, &cmp = components, &ctx = context]() mutable {
            process_range(cmp, ctx, j, k);
        };
        async::queue_job(job);
    }

    // Process final job on main thread
    process_range(components, context, end, chunks.back());
    async::wait();
}
