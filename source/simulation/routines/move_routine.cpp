#include "move_routine.h"
#include "common/constants/async_constants.h"
#include "simulation/packets/move_packet.h"

using move_iterator = sim::move_packet::move_iterator;

// =======================================================================================

void sim::move_routine(move_packet& pkt, ez::thread_pool* const tp) {
    move_iterator from = pkt.move_begin();
    const move_iterator to = pkt.move_end();
    if (from == to) { return; }

    // Process on thread pool if one was provided
    if (tp) {
        // Determine chunk size (# of move data instances to process per chunk)
        const u32 c_count = tp->num_workers() * TH_FACTOR_MOVE_ROUTINE;
        const u32 c_size = std::distance(from, to) / c_count;

        // Process move data range in parallel
        ez::parallel_for_each(*tp, from, to, c_size, [](sd::move& m) {
            m.apply();
        });

    // Process on single thread if no thread pool was provided
    } else while (from != to) {
        from->apply();
        from++;
    }
}

// =======================================================================================
