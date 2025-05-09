#include "database/database.h"
#include "simulation/simulation.h"

int main() {
    Database db;
    db.initialize();
    Simulation sim(db);
    sim.initialize();

    return 0;
}
