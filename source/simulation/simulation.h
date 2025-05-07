#ifndef SIMULATION_H
#define SIMULATION_H

#include "../utils/time.h"

class Simulation {
public:
    void step();
private:
    Time m_current;
};

#endif
