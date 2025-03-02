#include "system_generator.h"
#include "../mapobjects/system.h"
#include "../mapobjects/system_object.h"
#include "../motion/orbit.h"

System* SystemGenerator::generate() const {
    System* new_system = new System;
    new_system->m_primary = new SystemObject;
    new_system->set_trajectory(nullptr);

    // Mercury
    System* new_planet = new System;
    new_planet->m_primary = new SystemObject;
    Orbit* orbit = new Orbit;
    orbit->c_system = new_system;
    orbit->m_radius = 0.39 / 63240;
    orbit->m_angular = 0.0;
    orbit->m_angular_velocity = 2 * std::numbers::pi / (88 * 24);
    new_planet->set_trajectory(orbit);
    new_system->m_dependents.push_back(new_planet);

    // Venus
    new_planet = new System;
    new_planet->m_primary = new SystemObject;
    orbit = new Orbit;
    orbit->c_system = new_system;
    orbit->m_radius = 0.72 / 63240;
    orbit->m_angular = 0.0;
    orbit->m_angular_velocity = 2 * std::numbers::pi / (225 * 24);
    new_planet->set_trajectory(orbit);
    new_system->m_dependents.push_back(new_planet);

    // Earth
    new_planet = new System;
    new_planet->m_primary = new SystemObject;
    orbit = new Orbit;
    orbit->c_system = new_system;
    orbit->m_radius = 1.0 / 63240;
    orbit->m_angular = 0.0;
    orbit->m_angular_velocity = 2 * std::numbers::pi / (365 * 24);
    new_planet->set_trajectory(orbit);
    new_system->m_dependents.push_back(new_planet);

    // Luna
    System* moon = new System;
    moon->m_primary = new SystemObject;
    orbit = new Orbit;
    orbit->c_system = new_planet;
    orbit->m_radius = 0.00257 / 63240;
    orbit->m_angular = 0.0;
    orbit->m_angular_velocity = 2 * std::numbers::pi / (27 * 24);
    moon->set_trajectory(orbit);
    new_planet->m_dependents.push_back(moon);

    // Mars
    new_planet = new System;
    new_planet->m_primary = new SystemObject;
    orbit = new Orbit;
    orbit->c_system = new_system;
    orbit->m_radius = 1.52 / 63240;
    orbit->m_angular = 0.0;
    orbit->m_angular_velocity = 2 * std::numbers::pi / (687 * 24);
    new_planet->set_trajectory(orbit);
    new_system->m_dependents.push_back(new_planet);

    // Jupiter
    new_planet = new System;
    new_planet->m_primary = new SystemObject;
    orbit = new Orbit;
    orbit->c_system = new_system;
    orbit->m_radius = 5.2 / 63240;
    orbit->m_angular = 0.0;
    orbit->m_angular_velocity = 2 * std::numbers::pi / (4333 * 24);
    new_planet->set_trajectory(orbit);
    new_system->m_dependents.push_back(new_planet);

    // Saturn
    new_planet = new System;
    new_planet->m_primary = new SystemObject;
    orbit = new Orbit;
    orbit->c_system = new_system;
    orbit->m_radius = 9.54 / 63240;
    orbit->m_angular = 0.0;
    orbit->m_angular_velocity = 2 * std::numbers::pi / (10759 * 24);
    new_planet->set_trajectory(orbit);
    new_system->m_dependents.push_back(new_planet);

    // Uranus
    new_planet = new System;
    new_planet->m_primary = new SystemObject;
    orbit = new Orbit;
    orbit->c_system = new_system;
    orbit->m_radius = 19.2 / 63240;
    orbit->m_angular = 0.0;
    orbit->m_angular_velocity = 2 * std::numbers::pi / (30687 * 24);
    new_planet->set_trajectory(orbit);
    new_system->m_dependents.push_back(new_planet);

    // Neptune
    new_planet = new System;
    new_planet->m_primary = new SystemObject;
    orbit = new Orbit;
    orbit->c_system = new_system;
    orbit->m_radius = 30.06 / 63240;
    orbit->m_angular = 0.0;
    orbit->m_angular_velocity = 2 * std::numbers::pi / (60190 * 24);
    new_planet->set_trajectory(orbit);
    new_system->m_dependents.push_back(new_planet);

    return new_system;
}
