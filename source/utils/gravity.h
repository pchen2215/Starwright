#ifndef __GRAVITY_H
#define __GRAVITY_H

#include "constants.h"

namespace gravity {

    /// <summary>
    /// Computes the force of gravitation acceleration between two bodies.
    /// The simplification, only the mass of the more massive body is considered.
    /// </summary>
    /// <param name="m">The mass of the more massive body in kg.</param>
    /// <param name="d">The distance between the two bodies in m.</param>
    /// <returns>The gravitation acceleration in m/s^2.</returns>
    constexpr inline double acceleration_surface(double m, double d) {
        assert(d != 0.0);
        return (constants::G_SURFACE * m) / (d * d);
    }

    /// <summary>
    /// Computes the force of gravitation acceleration between two bodies.
    /// The simplification, only the mass of the more massive body is considered.
    /// </summary>
    /// <param name="m">The mass of the more massive body in earth masses.</param>
    /// <param name="d">The distance between the two bodies in AU.</param>
    /// <returns>The gravitation acceleration in AU/minutes^2.</returns>
    constexpr inline double acceleration_space(double m, double d) {
        assert(d != 0.0);
        return (constants::G_SPACE * m) / (d * d);
    }

    /// <summary>
    /// Computes the magnitude of initial velocity required to stay in perfectly
    /// circular orbit around a central mass. The velocity should be in a direction
    /// perpendicular to the direction of gravitational attraction.
    /// </summary>
    /// <param name="m">The mass of the central body in earth masses.</param>
    /// <param name="d">The distance from the central body in AU.</param>
    /// <returns>The magnitude of initial velocity for a circular orbit in
    /// AU/minute.</returns>
    inline double init_velocity(double m, double d) {
        assert(d != 0.0);
        return std::sqrt(constants::G_SPACE * m / d);
    }

}

#endif
