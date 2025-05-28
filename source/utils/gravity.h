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
        return (constants::G_SPACE * m) / (d * d);
    }

    inline double compute_init_velocity_surface(double m, double d) {
        assert(d != 0.0);
        return std::sqrt(constants::G_SURFACE * m / d);
    }

    inline double compute_init_velocity_astronomical(double m, double d) {
        assert(d != 0.0);
        return std::sqrt(constants::G_SPACE * m / d);
    }

}

#endif
