#include "simulation.h"
#include "components/all_components.h"
#include "procedures/all_procedures.h"

void Simulation::initialize() {
    // Initialize move context
    vec2 corner = { 6000, 6000 };
    corner = units::ly_to_au(corner);
    _move_ctx.initialize(rect(corner, corner * -1));
}

void Simulation::tick() {
    // Increment the current timestamp
    _db.time.step(1);

    // Check for update cycles
    if (_db.time.minute() % 10 == 0) {
        ctxproc::orbit_procedure(_move_ctx);
        ctxproc::move_procedure(_move_ctx);
    }
}
