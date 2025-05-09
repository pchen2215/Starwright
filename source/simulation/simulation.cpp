#include "simulation.h"

#include "util/random.h"

Simulation::Simulation(Database& database): _database(database) { }

void Simulation::initialize() {
    _ecsctl.initialize();

    assert(_ecsctl.get_listview<MoveComponent>().size() == 0);
    assert(_ecsctl.get_listview_const<MoveComponent>().size() == 0);

    /// TODO: implement
    /// 
    /// Essentially, this function should initialize the Entity Component System
    /// and then translate all data stored in the database to entities and
    /// components in the ECS.

}

void Simulation::step() {

    /// TODO: implement
    ///
    /// This function advances the simulation by the base time unit (1 minute).

}
