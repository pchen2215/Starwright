#include "system_generator.h"
#include "../mapobjects/system.h"
#include "../mapobjects/system_object.h"
#include "../motion/orbit.h"

System* SystemGenerator::generate() const {
    System* new_system = new System;
    new_system->m_primary = new SystemObject(new_system);
    new_system->m_primary->radius = 0.00465047;
    new_system->set_trajectory(nullptr);

    // Mercury
    System* planet = new System;
    planet->m_primary = new SystemObject(planet);
    planet->m_primary->radius = 0.00001631;
    planet->set_trajectory(new Orbit(new_system, 0.39, Time(88 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
    new_system->m_members.push_back(planet);

    // Venus
    planet = new System;
    planet->m_primary = new SystemObject(planet);
    planet->m_primary->radius = 0.00004045;
    planet->set_trajectory(new Orbit(new_system, 0.72, Time(225 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
    new_system->m_members.push_back(planet);

    // Earth
    planet = new System;
    planet->m_primary = new SystemObject(planet);
    planet->m_primary->radius = 0.00004259;
    planet->set_trajectory(new Orbit(new_system, 1.0, Time(365 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
    new_system->m_members.push_back(planet);

    // Luna
    System* moon = new System;
    moon->m_primary = new SystemObject(moon);
    moon->m_primary->radius = 0.00001161;
    moon->set_trajectory(new Orbit(planet, 0.00257, Time(27 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
    planet->m_members.push_back(moon);

    // Mars
    planet = new System;
    planet->m_primary = new SystemObject(planet);
    planet->m_primary->radius = 0.00002266;
    planet->set_trajectory(new Orbit(new_system, 1.52, Time(687 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
    new_system->m_members.push_back(planet);

    // Jupiter
    planet = new System;
    planet->m_primary = new SystemObject(planet);
    planet->m_primary->radius = 0.00046733;
    planet->set_trajectory(new Orbit(new_system, 5.2, Time(4333 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
    new_system->m_members.push_back(planet);

    // Jovian moons
    {
        // Io
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00001218;
        moon->set_trajectory(new Orbit(planet, 0.00282, Time(1.7627 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Europa
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00001043;
        moon->set_trajectory(new Orbit(planet, 0.00449, Time(3.5255 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Ganymede
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00001761;
        moon->set_trajectory(new Orbit(planet, 0.00716, Time(7.1556 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Callisto
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00001611;
        moon->set_trajectory(new Orbit(planet, 0.01259, Time(16.69 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);
    }

    // Saturn
    planet = new System;
    planet->m_primary = new SystemObject(planet);
    planet->m_primary->radius = 0.00038926;
    planet->set_trajectory(new Orbit(new_system, 9.54, Time(10759 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
    new_system->m_members.push_back(planet);

    // Saturnian moons
    {
        // Mimas
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00000132;
        moon->set_trajectory(new Orbit(planet, 0.00124, Time(0.942 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Enceladus
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00000169;
        moon->set_trajectory(new Orbit(planet, 0.00159, Time(1.37 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Tethys
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00000355;
        moon->set_trajectory(new Orbit(planet, 0.00197, Time(1.887 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Dione
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00000375;
        moon->set_trajectory(new Orbit(planet, 0.00252, Time(2.736 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Rhea
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.0000051;
        moon->set_trajectory(new Orbit(planet, 0.00352, Time(4.517 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Titan
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00001721;
        moon->set_trajectory(new Orbit(planet, 0.00816, Time(15.945 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Iapetus
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00000491;
        moon->set_trajectory(new Orbit(planet, 0.0238, Time(79.331 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);
    }

    // Uranus
    planet = new System;
    planet->m_primary = new SystemObject(planet);
    planet->m_primary->radius = 0.00016953;
    planet->set_trajectory(new Orbit(new_system, 19.2, Time(30687 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
    new_system->m_members.push_back(planet);

    // Uranian moons
    {
        // Miranda
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00000491;
        moon->set_trajectory(new Orbit(planet, 0.000868, Time(1.4138 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Ariel
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00000387;
        moon->set_trajectory(new Orbit(planet, 0.00128, Time(2.5207 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Umbriel
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00000391;
        moon->set_trajectory(new Orbit(planet, 0.00177, Time(4.1445 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Titania
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00000527;
        moon->set_trajectory(new Orbit(planet, 0.00291, Time(8.7064 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);

        // Oberon
        moon = new System;
        moon->m_primary = new SystemObject(moon);
        moon->m_primary->radius = 0.00000509;
        moon->set_trajectory(new Orbit(planet, 0.0039, Time(13.464 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
        planet->m_members.push_back(moon);
    }

    // Neptune
    planet = new System;
    planet->m_primary = new SystemObject(planet);
    planet->m_primary->radius = 0.00016459;
    planet->set_trajectory(new Orbit(new_system, 30.06, Time(60190 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
    new_system->m_members.push_back(planet);

    // Triton
    moon = new System;
    moon->m_primary = new SystemObject(moon);
    moon->m_primary->radius = 0.00000905;
    moon->set_trajectory(new Orbit(planet, 0.00237, Time(5.8769 * 24 * 60), Orbit::Direction::COUNTERCLOCKWISE));
    planet->m_members.push_back(moon);

    return new_system;
}
