#include "simulation.h"
#include "game/defines.h"

Simulation::Simulation(Database& database): _database(database), _current_time(calendar::EPOCH) { }

void Simulation::initialize() {

    /// TODO: implement
    ///
    /// Essentially, this function should initialize the Entity Component System
    /// and then translate all data stored in the database to entities and
    /// components in the ECS.
    ///
    /// _current_time should be set to the time indicated in the database.

    _move_system.initialize();
}

void Simulation::step() {
    // Advance time
    _current_time.step(SIMULATION_INTERVAL);

    // Check which updates to run
    enum Interval { TEN_MINUTE, HOUR, DAY, MONTH, YEAR };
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
    /// 1. Decision
    /// 2. Movement
    /// 3. Collision

    if (update[Interval::TEN_MINUTE]) { _move_system.run(); }
}

const calendar::Time& Simulation::time() const { return _current_time; }
