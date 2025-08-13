#ifndef __PHYSICS_H
#define __PYHSICS_H

// Same-directory headers
#include "math.h"

// TEMP
#include "utils/units.h"
// TEMP

namespace physics {

    // Gravitational constant in (m^3)/(kg * s^2)
    constexpr double G = 6.6743e-11;

    /// <summary>
    /// Computes the force of gravitational acceleration exerted by a mass.
    /// For simplification, only the mass of the more massive body is considered.
    /// </summary>
    /// <param name="m">The mass of the more massive body, in kg.</param>
    /// <param name="d">The distance between the two bodies, in m.</param>
    /// <returns>The magnitude of gravitational acceleration in m/s^2.</returns>
    inline double surface_gravitation(double m, double d) {
        assert(d != 0.0);
        return (G * m) / std::pow(d, 2);
    }

    /// <summary>
    /// Computes the force of gravitational acceleration exerted by a mass.
    /// For simplification, only the mass of the more massive body is considered.
    /// </summary>
    /// <param name="m">The mass of the more massive body, in Earth masses.</param>
    /// <param name="d">The distance between the two bodies, in AU.</param>
    /// <returns>The magnitude of gravitational acceleration in AU/minutes^2.</returns>
    inline double space_gravitation(double m, double d) {
        assert(d != 0.0);
        constexpr double CONVERSION = 3600 * math::pow(units::M_TO_AU, 3)
                                      / units::KG_TO_EARTH_MASS;
        return (G * CONVERSION * m) / std::pow(d, 2);
    }

    /// <summary>
    /// Calculates the magnitude of initial velocity required for an object to
    /// remain in a stable, perfectly circular orbit around a more massive object.
    /// The direction of the velocity must be perpendicular to the direction to the
    /// object being orbited.
    /// </summary>
    /// <param name="m">The mass of the more massive object, in Earth masses.</param>
    /// <param name="d">The distance between the two objects, in AU.</param>
    /// <returns>The magnitude of velocity needed to remain in circular orbit.</returns>
    inline double base_init_velocity(double m, double d) {
        assert(d != 0.0);
        constexpr double CONVERSION = 3600 * math::pow(units::M_TO_AU, 3)
                                      / units::KG_TO_EARTH_MASS;
        return std::sqrt(G * CONVERSION * m / d);
    }

}

#endif
