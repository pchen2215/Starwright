#include "system_generator.h"
#include "../mapobjects/system.h"
#include "../mapobjects/system_object.h"
#include "../motion/orbit.h"

System* SystemGenerator::generate() const {
    System* new_system = new System;
    new_system->m_primary = new SystemObject;
    new_system->set_trajectory(nullptr);

    // Mercury
    System* planet = new System;
    planet->m_primary = new SystemObject;
    planet->set_trajectory(new Orbit(new_system, 0.39, Time(88 * 24 * 60)));
    new_system->m_dependents.push_back(planet);

    // Venus
    planet = new System;
    planet->m_primary = new SystemObject;
    planet->set_trajectory(new Orbit(new_system, 0.72, Time(225 * 24 * 60)));
    new_system->m_dependents.push_back(planet);

    // Earth
    planet = new System;
    planet->m_primary = new SystemObject;
    planet->set_trajectory(new Orbit(new_system, 1.0, Time(365 * 24 * 60)));
    new_system->m_dependents.push_back(planet);

    // Luna
    System* moon = new System;
    moon->m_primary = new SystemObject;
    moon->set_trajectory(new Orbit(planet, 0.00257, Time(27 * 24 * 60)));
    planet->m_dependents.push_back(moon);

    // Mars
    planet = new System;
    planet->m_primary = new SystemObject;
    planet->set_trajectory(new Orbit(new_system, 1.52, Time(687 * 24 * 60)));
    new_system->m_dependents.push_back(planet);

    // Jupiter
    planet = new System;
    planet->m_primary = new SystemObject;
    planet->set_trajectory(new Orbit(new_system, 5.2, Time(4333 * 24 * 60)));
    new_system->m_dependents.push_back(planet);

    // Jovian moons

    // Io
    moon = new System;
    moon->m_primary = new SystemObject;
    moon->set_trajectory(new Orbit(planet, 0.00282, Time(1.7627 * 24 * 60)));
    planet->m_dependents.push_back(moon);

    // Europa
    moon = new System;
    moon->m_primary = new SystemObject;
    moon->set_trajectory(new Orbit(planet, 0.00449, Time(3.5255 * 24 * 60)));
    planet->m_dependents.push_back(moon);

    // Ganymede
    moon = new System;
    moon->m_primary = new SystemObject;
    moon->set_trajectory(new Orbit(planet, 0.00716, Time(7.1556 * 24 * 60)));
    planet->m_dependents.push_back(moon);

    // Callisto
    moon = new System;
    moon->m_primary = new SystemObject;
    moon->set_trajectory(new Orbit(planet, 0.01259, Time(16.69 * 24 * 60)));
    planet->m_dependents.push_back(moon);

    // Saturn
    planet = new System;
    planet->m_primary = new SystemObject;
    planet->set_trajectory(new Orbit(new_system, 9.54, Time(10759 * 24 * 60)));
    new_system->m_dependents.push_back(planet);

    // Uranus
    planet = new System;
    planet->m_primary = new SystemObject;
    planet->set_trajectory(new Orbit(new_system, 19.2, Time(30687 * 24 * 60)));
    new_system->m_dependents.push_back(planet);

    // Neptune
    planet = new System;
    planet->m_primary = new SystemObject;
    planet->set_trajectory(new Orbit(new_system, 30.06, Time(60190 * 24 * 60)));
    new_system->m_dependents.push_back(planet);

    return new_system;
}
