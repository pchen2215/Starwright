#include "all_procedures.h"
#include "common/math/math.h"
#include "common/math/physics.h"

/// <summary>
/// Processes a single star system in the kmove data vector.
/// </summary>
/// <param name="data">The data vector.</param>
/// <param name="idx">The index of the star system in the vector.</param>
static void process_star_system(std::vector<ctx::kmove>& data, u32 idx) {
    const ctx::kmove& kmove_s = data[idx];

    // Process first-level kmove data (planets)
    idx++;
    for (u32 j = 0; j < kmove_s.num_satellites; j++) {
        ctx::kmove& kmove_p = data[idx];

        // Find distance
        ez::vec2d offset = kmove_p.move.position - kmove_s.move.position;
        double dist = ez::magnitude(offset);

        // Calculate delta-v from gravity
        double grav = phys::gravity_em_au(kmove_s.mass, dist);
        grav *= -math::pow(MOVE_INTERVAL, 2) / dist;
        kmove_p.delta_v = offset * grav;
        kmove_p.move.velocity += kmove_p.delta_v;

        // Process second-level kmove data (moons)
        idx++;
        for (u32 k = 0; k < kmove_p.num_satellites; k++, idx++) {
            ctx::kmove& kmove_m = data[idx];

            // Find distance
            offset = kmove_m.move.position - kmove_p.move.position;
            dist = ez::magnitude(offset);

            // Calculate delta-v from gravity
            grav = phys::gravity_em_au(kmove_p.mass, dist);
            grav *= -math::pow(MOVE_INTERVAL, 2) / dist;
            kmove_m.delta_v = kmove_p.delta_v + offset * grav;
            kmove_m.move.velocity += kmove_m.delta_v;
            kmove_m.move.apply();
        }

        // Finalize planet position
        kmove_p.move.apply();
    }
}

void ctxproc::orbit_procedure(ctx::MoveStorage& storage, ez::thread_pool* tp) {
    // Set aliases
    std::vector<ctx::kmove>& data = storage._kmove_data;
    const std::vector<u32>& chunks = storage._kmove_chunks;

    // Process all kmove data
    if (tp) {
        // Determine chunk size (# of star systems to process per chunk)
        const u32 c_count = tp->num_workers() * 4;
        const u32 c_size = chunks.size() / c_count;

        // Process kmove data vector in parallel
        auto task = [&data](const u32 idx) { process_star_system(data, idx); };
        ez::parallel_for_each(*tp, chunks.begin(), chunks.end(), c_size, task);

    // Process on single thread if no thread pool was provided
    } else for (const u32 idx: chunks) { process_star_system(data, idx); }
}
