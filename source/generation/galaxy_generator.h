#ifndef GALAXY_GENERATOR_H
#define GALAXY_GENERATOR_H

#include "system_generator.h"
#include "../utils/ellipse.h"

class Galaxy;
class GalaxyGenerator {
public:
    enum Spin {
        CLOCKWISE, COUNTERCLOCKWISE
    };

    /**
     * @brief Default constructor.
     */
    GalaxyGenerator();

    /**
     * @brief Generates a galaxy according to generator configuration.
     * @returns A pointer to the new galaxy.
     */
    Galaxy* generate() const;

    // General settings
private:
    int m_num_stars;
    Spin m_spin;
    long double m_radius;
    std::vector<SystemGenerator> m_predefined;

    std::vector<Ellipse> m_density_waves;
    void generate_density_waves();
};

#endif
