#ifndef __SIMULATION_H
#define __SIMULATION_H

// Same-directory headers
#include "effect_system.h"
#include "modules/all.h"

// Other-directory headers
#include "common/data_structures/index_map.h"
#include "common/id.h"
#include "common/math/aabb.h"
#include "game/camera/camera.h"

// External headers
#include <chrono>
#include <SFML/Graphics.hpp>

// TEMP
#include "generate/galaxy.h"
// TEMP

class Simulation {
    friend class EffectSystem;
public:
    Simulation();

    /// <summary>
    /// Initializes the simulation.
    /// </summary>
    void initialize();

    /// <summary>
    /// Terminates the simulation.
    /// </summary>
    void terminate();

    /// <summary>
    /// Runs the simulation for the given number of steps.
    /// </summary>
    /// <param name="steps">The number of steps to run.</param>
    void run(uint64 steps);

    /// <summary>
    /// Runs the simulation for the given duration of time.
    /// </summary>
    /// <param name="duration">The number of nanoseconds to run for.</param>
    void run_for(std::chrono::nanoseconds duration);

    /// <summary>
    /// Retrieves the current timestamp in the simulation.
    /// </summary>
    /// <returns>The timestamp.</returns>
    const Timestamp& now() const;

    /// <summary>
    /// Renders the galaxy map to the window.
    /// </summary>
    /// <param name="window">The window to render to.</param>
    /// <param name="camera">The game camera.</param>
    void render_map(sf::RenderWindow& window, const Camera& camera) const;

    // TEMP
    void generate() {
        auto density_waves = generate::make_density_waves(generate::GalaxySpin::CLOCKWISE);
        auto systems = generate::make_galaxy(5000 * units::LY_TO_AU, density_waves);
        systems.push_back({ 0, 0 });
        for (const vec2& system: systems) { _move_module.test_generate_node(system); }
        _move_module.test_generate_node_finish();

        constexpr int NUM_SHIPS = 4000;
        double speed = 1.0 / 1440;
        double delta = 2 * std::numbers::pi / NUM_SHIPS;
        for (int i = 0; i < NUM_SHIPS; i++) {
            vec2 velocity = { std::cos(delta * i), std::sin(delta * i) };
            _move_module.create_component(vec2(), velocity * speed);
        }
    }
    // TEMP

private:
    // Effects
    EffectSystem _effect_system;

    // Modules
    AgentModule _agent_module;
    AssetModule _asset_module;
    InventoryModule _inventory_module;
    MarketModule _market_module;
    MoveModule _move_module;
    TimeModule _time_module;
};

#endif
