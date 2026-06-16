#ifndef __DATA_ORBIT_H
#define __DATA_ORBIT_H

// =======================================================================================

#include "common/math/ellipse.h"
#include "common/math/math.h"

namespace rdat {

// =======================================================================================
// orbit CLASS DEFINITION
// =======================================================================================

    struct orbit {
    public: // ===================================================================
        // PUBLIC MEMBER TYPES

        enum direction: u8 {
            CW, // clockwise
            CCW // counter-clockwise
        };

        // =======================================================================
        // PUBLIC DATA MEMBERS

        const f64 ecc; // eccentricity
        const f64 ra; // radius of apoapsis in AU
        const f64 rp; // radius of periapsis in AU
        const f32 arg; // argument of periapsis
        const direction dir; // direction of orbit
        const u32 period; // period of orbit in minutes

        // =======================================================================
        // CONSTRUCTORS

        // Delete default constructor
        orbit() = delete;

        /// <summary>
        /// Value constructor.
        /// </summary>
        /// <param name="ra">The radius of apoapsis in AU.</param>
        /// <param name="rp">The radius of periapsis in AU.</param>
        /// <param name="arg">The argument of periapsis.</param>
        /// <param name="dir">The direction of orbit.</param>
        /// <param name="m">The mass of the central body in Earth-masses.</param>
        orbit(const f64 ra, const f64 rp, const f32 arg,
              const direction dir, const f64 m);

        // =======================================================================
        // PHYSICS OPERATIONS

        /// <summary>
        /// Finds the instantaneous velocity at periapsis of a body undertaking
        /// the kepler orbit.
        /// </summary>
        /// <param name="m">The mass of the central body in Earth-masses.</param>
        /// <returns>The instantaneous velocity vector at periapsis of a body
        /// undertaking the kepler orbit.</returns>
        mat::vec2d vel_p(const f64 m) const;

        /// <summary>
        /// Computes the point of periapsis relative to the central body.
        /// </summary>
        /// <returns>The point of periapsis in AU, relative to the central body.</returns>
        mat::vec2d periapsis() const {
            return { rp * std::cos(arg), rp * std::sin(arg) };
        }

        /// <summary>
        /// Computes the point of apoapsis relative to the central body.
        /// </summary>
        /// <returns>The point of apoapsis in AU, relative to the central body.</returns>
        mat::vec2d apoapsis() const {
            return { ra * std::cos(-arg), rp * std::sin(-arg) };
        }

        /// <summary>
        /// Generates an ellipse representing the trajectory of the kepler orbit.
        /// </summary>
        /// <returns>An ellipse representing the trajectory of the orbit.</returns>
        ellipse path() const {
            ellipse e;

            // Create ellipse
            e.semi_major = (ra + rp) / 2;
            e.semi_minor = std::sqrt(ra * rp);
            e.theta = arg;

            // Find center
            const f64 c = e.semi_major - rp;
            e.center = { -c * std::cos(e.theta), -c * std::sin(e.theta) };

            // Return
            return e;
        }
    };

    // TEMP
    inline std::array<orbit, 26> PRESET_KEPLER_ORBITS = {
        orbit(0.466697, 0.307499, mat::dtor(29.124), orbit::CCW, units::SOLAR_MASS_TO_EARTH_MASS),

        orbit(0.728213, 0.718440, mat::dtor(54.884), orbit::CCW, units::SOLAR_MASS_TO_EARTH_MASS),

        orbit(units::km_to_au(152097597.0), units::km_to_au(147098450.0), mat::dtor(114.20783), orbit::CCW, units::SOLAR_MASS_TO_EARTH_MASS),
        orbit(units::km_to_au(362600.0), units::km_to_au(405400.0), mat::dtor(0), orbit::CCW, 1.0),

        orbit(1.66621, 1.3814, mat::dtor(286.5), orbit::CCW, units::SOLAR_MASS_TO_EARTH_MASS),

        orbit(5.4570, 4.9506, mat::dtor(273.867), orbit::CCW, units::SOLAR_MASS_TO_EARTH_MASS),
        orbit(0.002830, 0.002808, mat::dtor(2.213), orbit::CCW, units::JUPITER_MASS_TO_EARTH_MASS),
        orbit(units::km_to_au(664862.0), units::km_to_au(676938.0), mat::dtor(0), orbit::CCW, units::JUPITER_MASS_TO_EARTH_MASS),
        orbit(units::km_to_au(1071600.0), units::km_to_au(1069200.0), mat::dtor(0), orbit::CCW, units::JUPITER_MASS_TO_EARTH_MASS),
        orbit(units::km_to_au(1897000.0), units::km_to_au(1869000.0), mat::dtor(0), orbit::CCW, units::JUPITER_MASS_TO_EARTH_MASS),

        orbit(10.1238, 9.0412, mat::dtor(339.392), orbit::CCW, units::SOLAR_MASS_TO_EARTH_MASS),
        orbit(units::km_to_au(189176.0), units::km_to_au(181902.0), mat::dtor(0), orbit::CCW, 95.159),
        orbit(units::km_to_au(239180.0), units::km_to_au(236895.0), mat::dtor(0), orbit::CCW, 95.159),
        orbit(units::km_to_au(294649.0), units::km_to_au(294590.0), mat::dtor(0), orbit::CCW, 95.159),
        orbit(units::km_to_au(378226.0), units::km_to_au(376565.0), mat::dtor(0), orbit::CCW, 95.159),
        orbit(units::km_to_au(527567.0), units::km_to_au(526512.0), mat::dtor(0), orbit::CCW, 95.159),
        orbit(units::km_to_au(1257060.0), units::km_to_au(1186680.0), mat::dtor(0), orbit::CCW, 95.159),
        orbit(units::km_to_au(3659387.0), units::km_to_au(3462252.0), mat::dtor(0), orbit::CCW, 95.159),

        orbit(20.0965, 18.2861, mat::dtor(96.998857), orbit::CCW, units::SOLAR_MASS_TO_EARTH_MASS),
        orbit(units::km_to_au(129558.0), units::km_to_au(129221.0), mat::dtor(0), orbit::CCW, 14.536),
        orbit(units::km_to_au(191129.0), units::km_to_au(190670.0), mat::dtor(0), orbit::CCW, 14.536),
        orbit(units::km_to_au(267037.0), units::km_to_au(264962.0), mat::dtor(0), orbit::CCW, 14.536),
        orbit(units::km_to_au(436300.0), units::km_to_au(435435.0), mat::dtor(0), orbit::CCW, 14.536),
        orbit(units::km_to_au(584336.0), units::km_to_au(582702.0), mat::dtor(0), orbit::CCW, 14.536),

        orbit(30.33, 29.81, mat::dtor(273.187), orbit::CCW, units::SOLAR_MASS_TO_EARTH_MASS),
        orbit(units::km_to_au(354800.0), units::km_to_au(354800.0), mat::dtor(0), orbit::CCW, 17.147),
    };

    inline orbit& KEPLER_ORBIT_MERCURY = PRESET_KEPLER_ORBITS[0];
    inline orbit& KEPLER_ORBIT_VENUS = PRESET_KEPLER_ORBITS[1];
    inline orbit& KEPLER_ORBIT_EARTH = PRESET_KEPLER_ORBITS[2];
    inline orbit& KEPLER_ORBIT_MARS = PRESET_KEPLER_ORBITS[4];
    inline orbit& KEPLER_ORBIT_JUPITER = PRESET_KEPLER_ORBITS[5];
    inline orbit& KEPLER_ORBIT_SATURN = PRESET_KEPLER_ORBITS[10];
    inline orbit& KEPLER_ORBIT_URANUS = PRESET_KEPLER_ORBITS[18];
    inline orbit& KEPLER_ORBIT_NEPTUNE = PRESET_KEPLER_ORBITS[24];
    // TEMP

}

// =======================================================================================
#endif
