#ifndef DATABASE_H
#define DATABASE_H

#include "../star.h"
#include "../planet.h"

class Database {
public:
    // @brief Default constructor.
    Database();

    /**
     * @brief Adds a star to the database.
     * @param star The star to add.
     * @returns The database ID of the new star.
     */
    size_t add_star(const Star& star);

    /**
     * @brief Adds a planet to the database.
     * @param planet The planet to add.
     * @returns The database ID of the new planet.
     */
    size_t add_planet(const Planet& planet);

    // @brief Observation reference to star database.
    const std::vector<Star>& stars;
    // @brief Observation reference to planet database.
    const std::vector<Planet>& planets;
private:
    std::vector<Star> m_stars;
    std::vector<Planet> m_planets;
};

#endif
