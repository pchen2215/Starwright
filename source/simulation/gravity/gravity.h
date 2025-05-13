#ifndef __GRAVITY_H
#define __GRAVITY_H

namespace gravity {

    /* Gravitational constant in (m^3)/(kg * s^2) */
    constexpr inline double G = 6.6743e-11;

    /// <summary>
    /// Computes the force of gravitational attraction between two bodies.
    /// For simplification, only the mass of the more massive body is considered.
    /// </summary>
    /// <param name="m">The mass of the more massive body.</param>
    /// <param name="r">The distance between the two bodies.</param>
    constexpr inline double compute_force(double m, double d) {
        assert(d != 0.0);
        return (G * m) / (d * d);
    }

}

#endif
