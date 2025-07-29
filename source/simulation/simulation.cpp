#include "simulation.h"
#include "render/shapes.h"

// TEMP
#include "generate/galaxy.h"
// TEMP

void Simulation::initialize() {
    // Initialize move system with galaxy bounding box
    vec2 corner = { 5500, 5500 };
    corner *= units::LY_TO_AU;
    _move_system.initialize(BoundingBox({ corner, corner * -1 }));

    // TEMP
    auto density_waves = generate::make_density_waves(generate::GalaxySpin::CLOCKWISE);
    auto systems = generate::make_galaxy(5000 * units::LY_TO_AU, density_waves);
    systems.push_back({ 0, 0 });
    for (const vec2& system: systems) { _move_system.test_generate_node(system); }
    // TEMP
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

void Simulation::render_map(sf::RenderWindow& window, const Camera& camera) const {
    std::vector<entityID> to_render = _move_system.query(camera.bounding_box());
    for (entityID id: to_render) {
        const move_component& move = _move_system.get_component(id);
        vec2 screen_pos = camera.galaxy_to_screen(move.position);
        if (to_render.size() > 25000) {
            render::draw_rect(window, screen_pos, 1.25, 1.25, color::WHITE);
        } else render::draw_circle(window, screen_pos, 1.125, color::WHITE);
    }
}
