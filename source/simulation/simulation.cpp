#include "simulation.h"
#include "procedures/all_procedures.h"

void Simulation::initialize() {
    // Initialize move context
    constexpr double radius = units::ly_to_au(5500);
    ez::rectd area = { -radius, -radius, radius * 2, radius * 2 };
    _move_storage.initialize(area);

    // TEMP set date to 3714
    constexpr u32 JANUARY_1_3714 = 1952848800;
    _timestamp.step(JANUARY_1_3714);
    // TEMP
}

void Simulation::tick(ez::thread_pool* tp) {
    // Increment the current timestamp
    _timestamp.step(1);

    // Check for update cycles
    if (_timestamp.minute() % MOVE_INTERVAL == 0) {
        ctxproc::orbit_procedure(_move_storage, tp);
        ctxproc::move_procedure(_move_storage, tp);
    }
}
