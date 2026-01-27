#ifndef __STATEDATA_KEPLER_ORBIT_H
#define __STATEDATA_KEPLER_ORBIT_H

// Higher-directory headers
#include "common/math/ellipse.h"
#include "common/math/physics.h"

namespace sd {

    struct kepler_orbit {
        double eccentricity = 0;
        double r_apoapsis = 0;
        double r_periapsis = 0;
        float argument = 0; // argument of periapsis
        uint32 period = 0;

        /// <summary>
        /// Constructs a kepler_orbit object.
        /// </summary>
        /// <param name="ra">The radius of apoapsis in AU.</param>
        /// <param name="rp">The radius of periapsis in AU.</param>
        /// <param name="a">The argument of periapsis in AU.</param>
        /// <param name="m">The mass of the central body in Earth-masses.</param>
        /// <returns>The constructed kepler_orbit object.</returns>
        static kepler_orbit create(double ra, double rp, float a, double m) {
            kepler_orbit k;
            k.eccentricity = (ra - rp) / (ra + rp);
            k.r_apoapsis = ra;
            k.r_periapsis = rp;
            k.argument = a;
            k.period = phys::orbital_period(m, (ra + rp) / 2);
            return k;
        }

        /// <summary>
        /// Computes the initial velocity at periapsis required to remain in stable orbit.
        /// </summary>
        /// <param name="m">The mass of the central body.</param>
        /// <returns>The initial velocity vector at periapsis required to remain in
        /// stable orbit.</returns>
        arcl::vec2d fit_init_velocity(double m) const {
            // Aliases
            const double& ra = r_apoapsis;
            const double& rp = r_periapsis;

            // Find magnitude of velocity
            const double semi_major = (ra + rp) / 2;
            const double mu = m * phys::G_ALT;
            const double magnitude = std::sqrt(mu * ((2 / rp) - (1 / semi_major)));

            // Create velocity vector in tangential direction to periapsis
            const double theta = argument + std::numbers::pi / 2;
            return { magnitude * std::cos(theta), magnitude * std::sin(theta) };
        }

        /// <summary>
        /// Computes the point of periapsis relative to the central body.
        /// </summary>
        /// <returns>The point of periapsis in AU, relative to the central body.</returns>
        arcl::vec2d periapsis() const {
            return { r_periapsis * std::cos(argument), r_periapsis * std::sin(argument) };
        }

        /// <summary>
        /// Computes the point of apoapsis relative to the central body.
        /// </summary>
        /// <returns>The point of apoapsis in AU, relative to the central body.</returns>
        arcl::vec2d apoapsis() const {
            return { r_apoapsis * std::cos(-argument), r_periapsis * std::sin(-argument) };
        }

        /// <summary>
        /// Generates an ellipse representing the trajectory of the kepler orbit.
        /// </summary>
        /// <returns>An ellipse representing the trajectory of the orbit.</returns>
        ellipse path() const {
            ellipse e;

            // Create ellipse
            e.semi_major = (r_apoapsis + r_periapsis) / 2;
            e.semi_minor = std::sqrt(r_apoapsis * r_periapsis);
            e.theta = argument;

            // Find center
            double c = e.semi_major - r_periapsis;
            e.center = { -c * std::cos(e.theta), -c * std::sin(e.theta) };

            // Return
            return e;
        }

    private:
        kepler_orbit() = default;
    };

    // TEMP
    inline std::array<kepler_orbit, 26> PRESET_KEPLER_ORBITS = {
        kepler_orbit::create(0.466697, 0.307499, units::dtor(29.124), units::SOLAR_MASS_TO_EARTH_MASS),

        kepler_orbit::create(0.728213, 0.718440, units::dtor(54.884), units::SOLAR_MASS_TO_EARTH_MASS),

        kepler_orbit::create(units::km_to_au(152097597.0), units::km_to_au(147098450.0), units::dtor(114.20783), units::SOLAR_MASS_TO_EARTH_MASS),
        kepler_orbit::create(units::km_to_au(362600.0), units::km_to_au(405400.0), units::dtor(0), 1.0),

        kepler_orbit::create(1.66621, 1.3814, units::dtor(286.5), units::SOLAR_MASS_TO_EARTH_MASS),

        kepler_orbit::create(5.4570, 4.9506, units::dtor(273.867), units::SOLAR_MASS_TO_EARTH_MASS),
        kepler_orbit::create(0.002830, 0.002808, units::dtor(2.213), units::JUPITER_MASS_TO_EARTH_MASS),
        kepler_orbit::create(units::km_to_au(664862.0), units::km_to_au(676938.0), units::dtor(0), units::JUPITER_MASS_TO_EARTH_MASS),
        kepler_orbit::create(units::km_to_au(1071600.0), units::km_to_au(1069200.0), units::dtor(0), units::JUPITER_MASS_TO_EARTH_MASS),
        kepler_orbit::create(units::km_to_au(1897000.0), units::km_to_au(1869000.0), units::dtor(0), units::JUPITER_MASS_TO_EARTH_MASS),

        kepler_orbit::create(10.1238, 9.0412, units::dtor(339.392), units::SOLAR_MASS_TO_EARTH_MASS),
        kepler_orbit::create(units::km_to_au(189176.0), units::km_to_au(181902.0), units::dtor(0), 95.159),
        kepler_orbit::create(units::km_to_au(239180.0), units::km_to_au(236895.0), units::dtor(0), 95.159),
        kepler_orbit::create(units::km_to_au(294649.0), units::km_to_au(294590.0), units::dtor(0), 95.159),
        kepler_orbit::create(units::km_to_au(378226.0), units::km_to_au(376565.0), units::dtor(0), 95.159),
        kepler_orbit::create(units::km_to_au(527567.0), units::km_to_au(526512.0), units::dtor(0), 95.159),
        kepler_orbit::create(units::km_to_au(1257060.0), units::km_to_au(1186680.0), units::dtor(0), 95.159),
        kepler_orbit::create(units::km_to_au(3659387.0), units::km_to_au(3462252.0), units::dtor(0), 95.159),

        kepler_orbit::create(20.0965, 18.2861, units::dtor(96.998857), units::SOLAR_MASS_TO_EARTH_MASS),
        kepler_orbit::create(units::km_to_au(129558.0), units::km_to_au(129221.0), units::dtor(0), 14.536),
        kepler_orbit::create(units::km_to_au(191129.0), units::km_to_au(190670.0), units::dtor(0), 14.536),
        kepler_orbit::create(units::km_to_au(267037.0), units::km_to_au(264962.0), units::dtor(0), 14.536),
        kepler_orbit::create(units::km_to_au(436300.0), units::km_to_au(435435.0), units::dtor(0), 14.536),
        kepler_orbit::create(units::km_to_au(584336.0), units::km_to_au(582702.0), units::dtor(0), 14.536),

        kepler_orbit::create(30.33, 29.81, units::dtor(273.187), units::SOLAR_MASS_TO_EARTH_MASS),
        kepler_orbit::create(units::km_to_au(354800.0), units::km_to_au(354800.0), units::dtor(0), 17.147),
    };

    inline kepler_orbit& KEPLER_ORBIT_MERCURY = PRESET_KEPLER_ORBITS[0];
    inline kepler_orbit& KEPLER_ORBIT_VENUS = PRESET_KEPLER_ORBITS[1];
    inline kepler_orbit& KEPLER_ORBIT_EARTH = PRESET_KEPLER_ORBITS[2];
    inline kepler_orbit& KEPLER_ORBIT_MARS = PRESET_KEPLER_ORBITS[4];
    inline kepler_orbit& KEPLER_ORBIT_JUPITER = PRESET_KEPLER_ORBITS[5];
    inline kepler_orbit& KEPLER_ORBIT_SATURN = PRESET_KEPLER_ORBITS[10];
    inline kepler_orbit& KEPLER_ORBIT_URANUS = PRESET_KEPLER_ORBITS[18];
    inline kepler_orbit& KEPLER_ORBIT_NEPTUNE = PRESET_KEPLER_ORBITS[24];
    // TEMP

}

#endif
