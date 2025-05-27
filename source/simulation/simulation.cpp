#include "simulation.h"
#include "component/component_list.h"
#include "game/defines.h"

// Simulation modules
#include "movement/movement.h"

/* REVISIT: these are temporary includes for the dummy simulation, should be removed eventually */
#include "gravity/gravity.h"
#include "component/move.h"

Simulation::Simulation(Database& database): _database(database), _current_time(calendar::EPOCH) { }

void Simulation::initialize() {

    /// TODO: implement
    ///
    /// Essentially, this function should initialize the Entity Component System
    /// and then translate all data stored in the database to entities and
    /// components in the ECS.
    ///
    /// _current_time should be set to the time indicated in the database.

    // test_init();
    strong_init();
}

void Simulation::step() {
    // Advance time
    _current_time.step(SIMULATION_INTERVAL);

    // Check which updates to run
    enum Interval {
        TEN_MINUTE, HOUR, DAY, MONTH, YEAR
    };

    const std::array<bool, Interval::YEAR + 1> update = {
        _current_time.minute() % 10 == 0,
        _current_time.minute() == 0,
        update[HOUR] && _current_time.hour() == 0,
        update[DAY] && _current_time.day() == 1,
        update[MONTH] && _current_time.month() == 1
    };

    /// TODO: implement
    ///
    /// The rest of this function should execute all systems on the registry while keeping in
    /// mind the order of execution of the systems. Some systems should only be executed on
    /// certain cycles (every 5 minutes, every month, etc).
    ///
    /// Tentative system execution order:
    /// 1.

    // Movement updates
    if (update[Interval::TEN_MINUTE]) {
        simulate::orbit_update(_orbit_trees);
    }
}

const calendar::Time& Simulation::time() const { return _current_time; }

/* REVISIT: these are temporary test functions, will need to remove once actual orbit/placement system is done */

void Simulation::test_init() {
    constexpr double star_mass = 332946.0;
    entity star = _entity_creator.create();
    ComponentList<component::move> move_list;
    _orbit_trees.push_back(OrbitTree(move_list, star, { 0.0, 0.0, 0.0, 0.0 }, star_mass));

    for (int i = 0; i < 8; i++) {
        double planet_mass = 1.0;
        double planet_dist = 1.0;
        double planet_velocity = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(star_mass, planet_dist);
        entity planet = _entity_creator.create();
        _orbit_trees.back().add<1>(planet, { planet_dist, 0.0, 0.0, planet_velocity }, planet_mass);

        if (i == 2) {
            double moon_dist = 384784000.0 * units::M_TO_AU;
            double moon_velocity = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(planet_mass, moon_dist);
            entity moon = _entity_creator.create();
            _orbit_trees.back().add<2>(moon, { moon_dist + planet_dist, 0.0, 0.0, moon_velocity + planet_velocity }, 0.0);
        }

        if (i == 4) for (int j = 0; j < 4; j++) {
            double moon_dist = 384784000.0 * units::M_TO_AU;
            double moon_velocity = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(planet_mass, moon_dist);
            entity moon = _entity_creator.create();
            _orbit_trees.back().add<2>(moon, { moon_dist + planet_dist, 0.0, 0.0, moon_velocity + planet_velocity }, 0.0);
        }

        if (i == 5) for (int j = 0; j < 7; j++) {
            double moon_dist = 384784000.0 * units::M_TO_AU;
            double moon_velocity = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(planet_mass, moon_dist);
            entity moon = _entity_creator.create();
            _orbit_trees.back().add<2>(moon, { moon_dist + planet_dist, 0.0, 0.0, moon_velocity + planet_velocity }, 0.0);
        }

        if (i == 6) for (int j = 0; j < 5; j++) {
            double moon_dist = 384784000.0 * units::M_TO_AU;
            double moon_velocity = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(planet_mass, moon_dist);
            entity moon = _entity_creator.create();
            _orbit_trees.back().add<2>(moon, { moon_dist + planet_dist, 0.0, 0.0, moon_velocity + planet_velocity }, 0.0);
        }

        if (i == 7) {
            double moon_dist = 384784000.0 * units::M_TO_AU;
            double moon_velocity = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(planet_mass, moon_dist);
            entity moon = _entity_creator.create();
            _orbit_trees.back().add<2>(moon, { moon_dist + planet_dist, 0.0, 0.0, moon_velocity + planet_velocity }, 0.0);
        }
    }
}

void Simulation::strong_init() {
    while (_orbit_trees.size() < 6000) {
        test_init();
    }
}
