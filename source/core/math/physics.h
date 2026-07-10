#ifndef __PHYSICS_H
#define __PHYSICS_H

#include "math.h"

namespace phys {

// ================================================================================================
// CONSTANTS

    // Gravitational constant in (m^3)/(kg * s^2)
    inline constexpr f64 G = 6.6743e-11;

    // Gravitational constant in (AU^3)/(Earth-masses * minute^2)
    inline constexpr f64 G_ALT = G * 3600 * mat::pow(units::dist::m_to_au(1), 3)
                                 / units::mass::KG_TO_EARTH_MASS;

// ================================================================================================
// KEPLER MATH

    // Solves eccentric anomaly in 4 Newton iterations
    // Uses current mean anomaly M and eccentricity e
    inline f64 eccentric_anomaly(f64 M, f64 e) {
        M -= mat::TAU * std::floor((M + mat::PI) / mat::TAU);
        f64 E = M + e * std::sin(M);
        for (i32 i = 0; i < 4; i++) {
            E -= (E - e * std::sin(E) - M) / (1 - e * std::cos(E));
        }
        return E;
    }

    // Using the specific guess for E, solves eccentric anomaly in 2 Newton iterations
    // Uses current mean anomaly M and eccentricity e
    inline f64 eccentric_anomaly(f64 M, f64 e, f64 E) {
        M -= mat::TAU * std::floor((M + mat::PI) / mat::TAU);
        E -= mat::TAU * std::rint((E - M) / mat::TAU); // wraparound guard for E
        return E - (E - e * std::sin(E) - M) / (1 - e * std::cos(E));
    }

// ================================================================================================
// ORBITAL MATH

    /// <summary>
    /// Solves the vis-viva equation for v.
    /// </summary>
    /// <param name="M">The mass of the central body in Earth-masses.</param>
    /// <param name="r">The distance between the two bodies in AU.</param>
    /// <param name="a">The length of the semi-major axis in AU.</param>
    /// <returns>The magnitude of velocity of the orbiting body.</returns>
    inline f64 vis_viva(const f64 M, const f64 r, const f64 a) {
        assert(M > 0 && r > 0 && a > 0);
        return std::sqrt(M * G_ALT * ((2 / r) - (1 / a)));
    }

    /// <summary>
    /// Calculates the radius of the gravitational sphere of influence of a body in AU.
    /// </summary>
    /// <param name="a">The distance between the bodies in AU.</param>
    /// <param name="m">The mass of the smaller body in Earth-masses.</param>
    /// <param name="M">The mass of the larger body in Earth-masses.</param>
    /// <returns>The radius of influence of the smaller body in AU.</returns>
    inline f64 laplace_rsoi(const f64 r, const f64 m, const f64 M) {
        assert(r > 0 && m > 0 && M > 0);
        return r * std::pow(m / M, 0.4);
    }

    /// <summary>
    /// Computes the orbital period of a body around a central mass.
    /// </summary>
    /// <param name="a">The length of the semi-major axis in AU.</param>
    /// <param name="M">The mass of the central body in Earth-masses.</param>
    /// <returns>The orbital period in minutes.</returns>
    inline u64 period(const f64 a, const f64 M) {
        assert(a > 0 && M > 0);
        const f64 mu = M * G_ALT;
        return 2 * mat::PI * std::sqrt(std::pow(a, 3) / mu);
    }

    /// <summary>
    /// Computes the magnitude of gravitational acceleration exerted by a mass. Only the
    /// mass of the more massive body is considered.
    /// </summary>
    /// <param name="m">The mass of the more massive body in kg.</param>
    /// <param name="d">The distance between the two bodies in m.</param>
    /// <returns>The magnitude of gravitational acceleration in m/s^2.</returns>
    inline f64 grav(const f64 m, const f64 d) {
        assert(m > 0 && d > 0);
        return m * G / std::pow(d, 2);
    }

    /// <summary>
    /// Calculates the acceleration vector due to gravity exerted by a body onto another
    /// body. Only the mass of the larger body is considered. Note that the returned value
    /// should always be multiplied by a constant MOVE_INTERVAL2 to ensure unit alignment
    /// in the simulation.
    /// </summary>
    /// <param name="m">The mass of the more massive body in Earth-masses.</param>
    /// <param name="offset">The offset vector between the bodies in AU.</param>
    /// <returns>The acceleration vector in AU/minutes^2.</returns>
    inline mat::vec2d grav_accel(const f64 m, mat::vec2d offset) {
        assert(m > 0 && mat::magnitude2(offset) > 0);
        offset *= m * G_ALT / std::pow(mat::magnitude(offset), 3);
        return -offset;
    }

}

#endif
