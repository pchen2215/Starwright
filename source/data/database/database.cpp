#include "database.h"

Database::Database():
    stars(m_stars), planets(m_planets) { }

size_t Database::add_star(const Star& star) {
    m_stars.push_back(star);
    return m_stars.size() - 1;
}

size_t Database::add_planet(const Planet& planet) {
    m_planets.push_back(planet);
    return m_planets.size() - 1;
}
