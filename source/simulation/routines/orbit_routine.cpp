#include "orbit_routine.h"
#include "common/constants/async_constants.h"
#include "common/constants/simulation_constants.h"
#include "common/math/physics.h"
#include "simulation/packages/move_package.h"

using kmove_iterator = sim::move_package::kmove_iterator;

// =======================================================================================

/// <summary>
/// Processes a sdat::kmove data chunk.
/// </summary>
/// <param name="it">An iterator to the beginning of the chunk.</param>
/// <returns>An iterator to the chunk after the processed chunk.</returns>
static kmove_iterator process_kmove_chunk(kmove_iterator it) {
    const sdat::kmove& kmove_s = *it++;

    // Process first-level kmove data (planets)
    for (u32 i = 0; i < kmove_s.num_satellites; i++) {
        sdat::kmove& kmove_p = *it++;

        // Calculate delta-v from gravity
        exl::vec2d offset = kmove_p.move.pos - kmove_s.move.pos;
        exl::vec2d grav = MOVE_INTERVAL2 * phys::grav_accel(kmove_s.mass, offset);
        kmove_p.dv = grav;
        kmove_p.move.vel += kmove_p.dv;

        // Process second-level kmove data (moons)
        for (u32 j = 0; j < kmove_p.num_satellites; j++) {
            sdat::kmove& kmove_m = *it++;

            // Calculate delta-v from gravity
            offset = kmove_m.move.pos - kmove_p.move.pos;
            grav = MOVE_INTERVAL2 * phys::grav_accel(kmove_p.mass, offset);
            kmove_m.dv = kmove_p.dv + grav;
            kmove_m.move.vel += kmove_m.dv;
        }
    }

    // Return
    return it;
}

// =======================================================================================

void sim::orbit_routine(move_package& pkg, exl::thread_pool* const tp) {
    kmove_iterator from = pkg.kmove_begin();
    const kmove_iterator to = pkg.kmove_end();
    if (from == to) { return; }

    // Process all kmove data
    if (tp) {
        const std::vector<u32>& chunks = pkg.kmove_chunks();

        // Determine chunk size (# of star systems to process per chunk)
        const u32 c_count = tp->num_workers() * TH_FACTOR_ORBIT_ROUTINE;
        const u32 c_size = chunks.size() / c_count;

        // Process kmove data range in parallel
        exl::parallel_for_each(*tp, chunks, c_size, [from](const u32 c) {
            process_kmove_chunk(from + c);
        });

    // Process on single thread if no thread pool was provided
    } else while (from != to) {
        from = process_kmove_chunk(from);
    }
}

// =======================================================================================
