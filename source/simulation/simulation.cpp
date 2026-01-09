#include "simulation.h"
#include "procedures/all_procedures.h"

void Simulation::initialize() {
    // Initialize move context
    vec2 corner = { 6000, 6000 };
    corner = units::ly_to_au(corner);
    _move_storage.initialize(rect(corner, corner * -1));

    // TEMP set date to 3714
    uint64 leap_years = 0;
    for (int i = 1; i < 3714; i++) if (sd::is_leap_year(i)) { leap_years++; }
    uint64 JANUARY_1_3714 = (525600 * (3713 - leap_years)) + (527040 * leap_years);
    _timestamp.step(JANUARY_1_3714);
    // TEMP
}

void Simulation::tick() {
    // Increment the current timestamp
    _timestamp.step(1);

    // Check for update cycles
    if (_timestamp.minute() % MOVE_INTERVAL == 0) {
        ctxproc::orbit_procedure(_move_storage);
        ctxproc::move_procedure(_move_storage);
    }
}
