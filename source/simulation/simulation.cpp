#include "simulation.h"

void Simulation::initialize() {
    m_entity_manager.initialize();
    m_component_manager.initialize();
}
