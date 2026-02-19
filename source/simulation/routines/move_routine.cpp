#include "move_routine.h"
#include "common/constants/async_constants.h"
#include "simulation/packets/move_packet.h"

using move_iterator = sim::move_packet::move_iterator;
using kmove_iterator = sim::move_packet::kmove_iterator;

// =======================================================================================

void sim::move_routine(move_packet& pkt, exl::thread_pool* const tp) {
    // Process on thread pool if one was provided
    if (tp) {
        const u32 c_count = tp->num_workers() * TH_FACTOR_MOVE_ROUTINE;

        { // Update move instances
            move_iterator from = pkt.move_begin();
            const move_iterator to = pkt.move_end();
            if (from != to) {
                const u32 c_size = std::distance(from, to) / c_count;
                exl::parallel_for_each(*tp, from, to, c_size, [](sd::move& m) {
                    m.apply();
                }, false);
            }
        }

        { // Update kmove instances
            kmove_iterator from = pkt.kmove_begin();
            const kmove_iterator to = pkt.kmove_end();
            if (from != to) {
                const u32 c_size = std::distance(from, to) / c_count;
                exl::parallel_for_each(*tp, from, to, c_size, [](sim::kmove& km) {
                    km.move.apply();
                });
            }
        }

    // Process on single thread if no thread pool was provided
    } else {
        for (move_iterator it = pkt.move_begin(); it != pkt.move_end(); it++) {
            it->apply();
        }
        for (kmove_iterator it = pkt.kmove_begin(); it != pkt.kmove_end(); it++) {
            it->move.apply();
        }
    }
}

// =======================================================================================
