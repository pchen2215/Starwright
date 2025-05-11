#ifndef __SIMULATION_H
#define __SIMULATION_H

#include "database/database.h"
#include "ecs/ecs.h"
#include "utils/time.h"

class Simulation {
public:
    Simulation() = delete;
    Simulation(Database& database);

    /// <summary>
    /// Initializes the simulation.
    /// The attached database must be loaded to initialize properly.
    /// Otherwise the simulation will not have data to run on.
    /// </summary>
    void initialize();

    /// <summary>
    /// Advances the simulation by one minute.
    /// </summary>
    void step();
private:
    Database& _database;
    EntityComponentCtl _ecsctl;

    Time _current_time; // in minutes since 00:00:00 on January 1, 3107
};

#endif
