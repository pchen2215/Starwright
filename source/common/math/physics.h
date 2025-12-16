#ifndef __PHYSICS_H
#define __PHYSICS_H

// Lower-level headers
#include "math.h"

namespace phys {

    // Gravitational constant in (m^3)/(kg * s^2)
    constexpr double G = 6.6743e-11;

    // Gravitational constant in (AU^3)/(Earth-masses * minute^2)
    constexpr double G_ALT = G * 3600 * math::pow(units::m_to_au(1.0), 3)
                             / units::KG_TO_EARTH_MASS;

    /// <summary>
    /// Computes the orbital period of a body around a central mass.
    /// </summary>
    /// <param name="m">The mass of the central body in Earth-masses.</param>
    /// <param name="a">The length of the semi-major orbital axis in AU.</param>
    /// <returns>The orbital period in minutes.</returns>
    inline uint64 orbital_period(double m, double a) {
        assert(m != 0 && a != 0);
        return 2 * std::numbers::pi * std::sqrt(std::pow(a, 3) / (m * G_ALT));
    }

    /// <summary>
    /// Computes the magnitude of gravitational acceleration
    /// exerted by a mass. Only the mass of the more massive
    /// body is considered.
    /// </summary>
    /// <param name="m">The mass of the more massive body in kg.</param>
    /// <param name="d">The distance between the two bodies in m.</param>
    /// <returns>The magnitude of gravitational acceleration in m/s^2.</returns>
    inline double gravity_kg_m(double m, double d) {
        assert(m != 0 && d != 0);
        return m * G / std::pow(d, 2);
    }

    /// <summary>
    /// Computes the magnitude of gravitational acceleration
    /// exerted by a mass. Only the mass of the more massive
    /// body is considered.
    /// </summary>
    /// <param name="m">The mass of the more massive body in Earth-masses.</param>
    /// <param name="d">The distance between the two bodies in AU.</param>
    /// <returns>The magnitude of gravitational acceleration in AU/minutes^2.</returns>
    inline double gravity_em_au(double m, double d) {
        assert(m != 0 && d != 0);
        return m * G_ALT / std::pow(d, 2);
    }

    /// <summary>
    /// Computes the magnitude of tangential velocity required for an object
    /// to remain in perfect circular orbit around a central body.
    /// </summary>
    /// <param name="m">The mass of the central body in Earth-masses.</param>
    /// <param name="d">The radius of stable orbit around the central body
    /// in AU.</param>
    /// <returns>The magnitude of tangential velocity required in AU/minute
    /// for the object to remain in perfect circular orbit around the central
    /// mass.</returns>
    inline double fit_init_velocity(double m, double d) {
        assert(m != 0 && d != 0);
        return std::sqrt(m * G_ALT / d);
    }

    /// <summary>
    /// Computes the magnitude of tangential velocity required for an object
    /// at an apsis to remain in stable orbit around a central body
    /// preserving the other given apsis.
    /// </summary>
    /// <param name="m">The mass of the central body in Earth-masses.</param>
    /// <param name="a1">The distance in AU from the central body to the
    /// apsis at which the orbiting object is currently located.</param>
    /// <param name="a2">The distance in AU from the central body to the
    /// opposite apsis.</param>
    /// <returns>The magnitude of tangential velocity at the given apsis in
    /// AU/minute required for the object to remain in stable orbit around
    /// the central mass with the specified apsides.</returns>
    inline double fit_init_velocity(double m, double a1, double a2) {
        assert(m != 0 && a1 != 0 && a2 != 0);
        const double semi_major = (a1 + a2) / 2;

        // Apply vis-viva equation and solve for v
        return std::sqrt(m * G_ALT * ((2 / a1) - (1 / semi_major)));
    }

}

#endif
