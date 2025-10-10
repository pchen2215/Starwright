#include "simulation.h"

// Simulation pipeline
#include "components/all.h"
#include "context/all.h"
#include "context/ctxbuild.h"
#include "procedures/all.h"

Simulation::Simulation(): _effect_system(*this) { }

void Simulation::initialize() {
    // Initialize economy modules
    _inventory_module.initialize(_asset_module);

    // Initialize move module 
    vec2 corner = { 5500, 5500 };
    corner *= units::LY_TO_AU;
    _move_module.initialize(AABB(corner, corner * -1));
}

void Simulation::terminate() {
    // TODO: gotta do this eventually
    // Basically, after terminate()-ing a system list,
    // you should be able to initialize it again and everything should work fine.
}

void Simulation::tick() {
    // Increment the current timestamp
    _time_module.now().step(1);

    // Check for update cycles
    if (_time_module.now().minute() % 10 == 0) {
        proc::run_orbit_procedure(ctxbuild::orbit_context(_move_module));
        proc::run_move_procedure(ctxbuild::move_context(_move_module));
    }
}

const Timestamp& Simulation::now() const { return _time_module.now(); }

std::vector<move_cmp_ID> Simulation::query_map(const AABB& bbox) const {
    return _move_module.query(bbox);
}
