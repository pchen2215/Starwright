#include "simulation.h"

void Simulation::initialize() {
    // Initialize move system with galaxy bounding box
    vec2 corner = { 5500, 5500 };
    corner *= units::LY_TO_AU;
    _move_system.initialize(BoundingBox({ corner, corner * -1 }));
}

void Simulation::terminate() {
    // TODO: gotta do this eventually
    // Basically, after terminate()-ing a system list,
    // you should be able to initialize it again and everything should work fine.
}

void Simulation::run(uint64 steps) {
    for (uint64 i = 0; i < steps; i++) {
        // Advance the current moment
        _moment.step(1);

        // Check for update cycles
        if (_moment.minute() % 10 == 0) { _move_system.run(); }
    }
}

void Simulation::run_for(std::chrono::nanoseconds duration) {
    auto start = std::chrono::steady_clock::now();
    while (std::chrono::steady_clock::now() - start < duration) { run(1); }
}

const calendar::Moment& Simulation::get_moment() const { return _moment; }
