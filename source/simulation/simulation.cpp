#include "simulation.h"

void simulation::initialize(system_list& list) {
    list.move_system.initialize(BoundingBox({ vec2(5500, 5500) * units::LY_TO_AU,
                                              vec2(-5500, -5500) * units::LY_TO_AU }));
}

void simulation::terminate(system_list& list) {
    // TODO: gotta do this eventually
    // Basically, after terminate()-ing a system list,
    // you should be able to initialize it again and everything should work fine.
}

void simulation::run(system_list& list, time::unit steps) {
    for (time::unit i = 0; i < steps; i++) {
        // Advance the current moment
        list.moment_time.step(1);

        // Check for update cycles
        if (list.moment_time.minute() % 10 == 0) { list.move_system.run(); }
    }
}
