#include "database/database.h"
#include "simulation/simulation.h"

int main() {
    Database db;
    db.initialize();
    Simulation sim(db);
    sim.initialize();

    for (int i = 0; i < (60 / 5) * 24; i++) {
        sim.step();
    }

    return 0;
}
