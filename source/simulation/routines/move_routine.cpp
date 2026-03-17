#include "move_routine.h"
#include "common/constants/async_constants.h"
#include "simulation/packages/move_package.h"
#include <execution>

// =======================================================================================

void sim::move_routine(move_package& pkg) {
    { // Process move data
        auto func = [](sdat::move& m) {
            m.apply();
        };
        std::for_each(std::execution::par, pkg.move_begin(), pkg.move_end(), func);
    }

    { // Process kmove data
        auto func = [](sdat::kmove& km) {
            km.move.apply();
        };
        std::for_each(std::execution::par, pkg.kmove_begin(), pkg.kmove_end(), func);
    }
}

// =======================================================================================
