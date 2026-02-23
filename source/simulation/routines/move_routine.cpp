#include "move_routine.h"
#include "common/constants/async_constants.h"
#include "simulation/packages/move_package.h"

using move_iterator = sim::move_package::move_iterator;
using kmove_iterator = sim::move_package::kmove_iterator;

// =======================================================================================

void sim::move_routine(move_package& pkg, exl::thread_pool* const tp) {
    // Process on thread pool if one was provided
    if (tp) {
        const u32 c_count = tp->num_workers() * TH_FACTOR_MOVE_ROUTINE;

        { // Update move instances
            move_iterator from = pkg.move_begin();
            const move_iterator to = pkg.move_end();
            if (from != to) {
                const u32 c_size = std::distance(from, to) / c_count;
                exl::parallel_for_each(*tp, from, to, c_size, [](sdat::move& m) {
                    m.apply();
                }, false);
            }
        }

        { // Update kmove instances
            kmove_iterator from = pkg.kmove_begin();
            const kmove_iterator to = pkg.kmove_end();
            if (from != to) {
                const u32 c_size = std::distance(from, to) / c_count;
                exl::parallel_for_each(*tp, from, to, c_size, [](sdat::kmove& km) {
                    km.move.apply();
                });
            }
        }

    // Process on single thread if no thread pool was provided
    } else {
        for (move_iterator it = pkg.move_begin(); it != pkg.move_end(); it++) {
            it->apply();
        }
        for (kmove_iterator it = pkg.kmove_begin(); it != pkg.kmove_end(); it++) {
            it->move.apply();
        }
    }
}

// =======================================================================================
