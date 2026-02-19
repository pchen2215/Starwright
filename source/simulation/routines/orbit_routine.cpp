#include "orbit_routine.h"
#include "common/constants/async_constants.h"
#include "common/math/physics.h"
#include "simulation/packets/move_packet.h"

using kmove_iterator = sim::move_packet::kmove_iterator;

// =======================================================================================

/// <summary>
/// Processes a sim::kmove data chunk.
/// </summary>
/// <param name="it">An iterator to the beginning of the chunk</param>
/// <returns>An iterator to the chunk after the processed chunk.</returns>
static kmove_iterator process_kmove_chunk(kmove_iterator it) {
    const sim::kmove& kmove_s = *it++;

    // Process first-level kmove data (planets)
    for (u32 i = 0; i < kmove_s.num_satellites; i++) {
        sim::kmove& kmove_p = *it++;

        // Find distance
        ez::vec2d offset = kmove_p.move.position - kmove_s.move.position;
        double dist = ez::magnitude(offset);

        // Calculate delta-v from gravity
        double grav = phys::gravity_em_au(kmove_s.mass, dist);
        grav *= -math::pow(MOVE_INTERVAL, 2) / dist;
        kmove_p.delta_v = offset * grav;
        kmove_p.move.velocity += kmove_p.delta_v;

        // Process second-level kmove data (moons)
        for (u32 j = 0; j < kmove_p.num_satellites; j++) {
            sim::kmove& kmove_m = *it++;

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

    // Return
    return it;
}

// =======================================================================================

void sim::orbit_routine(move_packet& pkt, ez::thread_pool* const tp) {
    const std::vector<u32>& chunks = pkt.kmove_chunks();
    kmove_iterator from = pkt.kmove_begin();
    const kmove_iterator to = pkt.kmove_end();
    if (from == to) { return; }

    // Process all kmove data
    if (tp) {
        // Determine chunk size (# of star systems to process per chunk)
        const u32 c_count = tp->num_workers() * TH_FACTOR_ORBIT_ROUTINE;
        const u32 c_size = chunks.size() / c_count;

        // Process kmove data range in parallel
        std::ranges::subrange range = { chunks.begin(), chunks.end() };
        ez::parallel_for_each(*tp, range, c_size, [from](const u32 c) {
            process_kmove_chunk(from + c);
        });

    // Process on single thread if no thread pool was provided
    } else while (from != to) {
        from = process_kmove_chunk(from);
    }
}

// =======================================================================================
