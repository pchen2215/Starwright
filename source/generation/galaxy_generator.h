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
    int m_num_arms;
    Spin m_spin;
    float m_spinal_star_ratio;
    long double m_radius;
    long double m_random_offset;
    long double m_core_density;
    long double m_arm_separation_distance;
    long double m_arm_random_offset;
    long double m_rotation;
    std::vector<SystemGenerator> m_predefined;
};

#endif
