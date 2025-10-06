#include "simulation.h"
#include "render/shapes.h"

// Simulation pipeline
#include "components/all.h"
#include "context/build/ctxbuild.h"
#include "context/all.h"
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

void Simulation::run(uint64 steps) {
    for (uint64 i = 0; i < steps; i++) {
        // Advance the current moment
        _time_module.now().step(1);

        // Check for update cycles
        if (_time_module.now().minute() % 10 == 0) {
            proc::run_orbit_procedure(ctxbuild::orbit_context(_move_module));
            proc::run_move_procedure(ctxbuild::move_context(_move_module));
        }
    }
}

void Simulation::run_for(std::chrono::nanoseconds duration) {
    auto start = std::chrono::steady_clock::now();
    while (std::chrono::steady_clock::now() - start < duration) { run(1); }
}

const Timestamp& Simulation::now() const { return _time_module.now(); }

void Simulation::render_map(sf::RenderWindow& window, const Camera& camera) const {
    std::vector<move_ID> to_render = _move_module.query(camera.bounding_box());
    for (move_ID id: to_render) {
        const move_cmp& cmp = _move_module.get_component(id);
        vec2 screen_pos = camera.galaxy_to_screen(cmp.position);
        if (to_render.size() > 25000) {
            render::draw_rect(window, screen_pos, 1.25, 1.25, color::WHITE);
        } else render::draw_circle(window, screen_pos, 1.125, color::WHITE);
    }
}
