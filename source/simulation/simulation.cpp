#include "simulation.h"

void simulation::initialize(state& state) {
    state.speed = speed::SPEED_2;
    state.move_system.initialize(BoundingBox({ vec2(5500, 5500) * units::LY_TO_AU,
                                              vec2(-5500, -5500) * units::LY_TO_AU }));
}

void simulation::terminate(state& state) {
    // TODO: gotta do this eventually
    // Basically, after terminate()-ing a system list,
    // you should be able to initialize it again and everything should work fine.
}

void simulation::run(state& state, uint64 steps) {
    for (time::unit i = 0; i < steps; i++) {
        // Advance the current moment
        state.moment_time.step(1);

        // Check for update cycles
        if (state.moment_time.minute() % 10 == 0) { state.move_system.run(); }
    }
}

void simulation::run_for(state& state, std::chrono::nanoseconds duration) {
    auto start = std::chrono::steady_clock::now();
    while (std::chrono::steady_clock::now() - start < duration) { run(state, 1); }
}
