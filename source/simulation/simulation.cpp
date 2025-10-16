#include "simulation.h"
#include "components/all.h"
#include "procedures/all.h"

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
        proc::run_orbit_procedure(move_ctx);
        proc::run_move_procedure(move_ctx);
    }
}
