#ifndef SIMULATION_H
#define SIMULATION_H

#include "database/database.h"
#include "ecs/ecs.h"

class Simulation {
public:
    Simulation() = delete;
    Simulation(Database& database);

    void initialize();

    void step();

private:
    Database& _database;
    EntityComponentCtl _ecsctl;

};

#endif
