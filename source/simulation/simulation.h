#ifndef SIMULATION_H
#define SIMULATION_H

#include "entity/entity.h"
#include "component/component.h"

class Simulation {
public:
    /**
     * @brief Initializes the Simulation.
     **/
    void initialize();

    /**
     * @brief Advances the Simulation by the base time interval.
     **/
    void step();

private:
    EntityManager m_entity_manager;
    ComponentManager m_component_manager;
};

#endif
