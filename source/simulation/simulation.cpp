#include "simulation.h"
#include "components/all_components.h"
#include "procedures/all_procedures.h"

void simulation::initialize() {
    // Initialize move context
    vec2 corner = { 5500, 5500 };
    corner *= units::LY_TO_AU;
    move_ctx.initialize(AABB(corner, corner * -1));
}

void simulation::tick() {
    // Increment the current timestamp
    dbase.time.step(1);

    // Check for update cycles
    if (dbase.time.minute() % 10 == 0) {
        ctxproc::orbit_procedure(move_ctx);
        ctxproc::move_procedure(move_ctx);
    }
}
