#ifndef __GRAVITY_H
#define __GRAVITY_H

namespace gravity {

    // Gravitational constant in (m^3)/(kg * s^2)
    constexpr inline double G1 = 6.6743e-11;
    // Gravitational constant in (AU^3)/(earth masses * minute^2)
    constexpr inline double G2 = 3600 * G1 * units::M_TO_AU * units::M_TO_AU
                                 * units::M_TO_AU / units::KG_TO_EARTH_MASS;

    constexpr inline double acceleration_surface(double m, double d) {
        assert(d != 0.0);
        return (G1 * m) / (d * d);
    }

    constexpr inline double acceleration_space(double m, double d) {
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

} // namespace gravity

#endif
