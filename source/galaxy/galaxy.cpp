#include "galaxy.h"
#include "../mapobjects/system.h"
#include "../generation/galaxy_generator.h"

#include <random>



void Galaxy::add_system(System& new_system) {
    m_systems.push_back(&new_system);
}

const std::vector<System*> Galaxy::systems() const {
    return m_systems;
}