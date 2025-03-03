#include "galaxy.h"
#include "../mapobjects/system.h"
#include "../generation/galaxy_generator.h"

#include <random>

Galaxy::Galaxy() { }
Galaxy::~Galaxy() {
    for (System* sys : m_systems) {
        delete sys;
    }
}

void Galaxy::add_system(System& new_system) {
    m_systems.push_back(&new_system);
}

std::vector<System*>& Galaxy::systems() {
    return m_systems;
}
