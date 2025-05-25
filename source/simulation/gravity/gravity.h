#ifndef __GRAVITY_H
#define __GRAVITY_H

#include "utils/units.h"

namespace gravity {

    // Gravitational constant in (m^3)/(kg * s^2)
    constexpr inline double G1 = 6.6743e-11;
    // Gravitational constant in (AU^3)/(earth masses * minute^2)
    constexpr inline double G2 = (3600 * G1 * units::M_TO_AU
                                  * units::M_TO_AU * units::M_TO_AU
                                  / units::KG_TO_EARTH_MASS);

    /// <summary>
    /// Computes the gravitational acceleration attraction between two bodies.
    /// For simplification, only the mass of the more massive body is considered.
    /// This version of the function handles units on the human scale and is meant
    /// for calculating the surface gravity of planets.
    /// </summary>
    /// <param name="m">The mass of the more massive body in kg.</param>
    /// <param name="d">The distance between the two bodies in m.</param>
    /// <returns>The magnitude of gravitational acceleration
    /// between the two bodies in m/s^2.</returns>
    constexpr inline double compute_acceleration_surface(double m, double d) {
        assert(d != 0.0);
        return (G1 * m) / (d * d);
    }

    /// <summary>
    /// Computes the gravitational acceleration attraction between two bodies.
    /// For simplification, only the mass of the more massive body is considered.
    /// This version of the function handles units on the astronomical scale and is
    /// meant for calculating the gravitation for orbits.
    /// </summary>
    /// <param name="m">The mass of the more massive body in Earth Masses.</param>
    /// <param name="d">The distance between the two bodies in AU.</param>
    /// <returns>The magnitude of gravitational acceleration
    /// between the two bodies in AU/minutes^2.</returns>
    constexpr inline double compute_acceleration_astronomical(double m, double d) {
        assert(d != 0.0);
        return (G2 * m) / (d * d);
    }

    inline double compute_init_velocity_surface(double m, double d) {
        assert(d != 0.0);
        return std::sqrt(G1 * m / d);
    }

    inline double compute_init_velocity_astronomical(double m, double d) {
        assert(d != 0.0);
        return std::sqrt(G2 * m / d);
    }

}

#endif
