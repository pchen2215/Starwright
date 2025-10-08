#ifndef __SIMULATION_H
#define __SIMULATION_H

// Same-directory headers
#include "effect_system.h"
#include "id.h"
#include "modules/all.h"

// Other-directory headers
#include "common/math/aabb.h"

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
    /// Increments the simulation by one tick.
    /// </summary>
    void tick();

    /// <summary>
    /// Retrieves the current timestamp in the simulation.
    /// </summary>
    /// <returns>The timestamp.</returns>
    const Timestamp& now() const;

    /// <summary>
    /// Queries the simulation for a list of map objects within the given
    /// bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <returns>The move IDs of all move components within the bounding box.</returns>
    std::vector<move_ID> query_map(const AABB& bbox) const;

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

    // TEMP
    const move_cmp& get_move_component(move_ID id) const { return _move_module.get_component(id); }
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
