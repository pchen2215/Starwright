#pragma once
#include "core/math/ellip.h"
#include <entt/entt.hpp>

namespace cmp {

    struct motion {
        mat::vec2d pos;
        mat::vec2d vel;

        constexpr void apply() { pos += vel; }
    };

    // Used to compute position as function of time
    struct kepler {
        f64 E = 0;      // cached eccentric anomaly used by gravity routine
        f64 e = 0;      // eccentricity
        f64 n = 0;      // mean motion
        f64 M0 = 0;     // mean anomaly at t = 0
        mat::vec2d p;   // semi-major axis
        mat::vec2d q;   // semi-minor axis
        mat::vec2d c;   // center of the ellipse

        /// <summary>
        /// Returns a valid kepler component
        /// </summary>
        /// <param name="e">Eccentricity</param>
        /// <param name="a">Semi-major axis</param>
        /// <param name="lp">Longitude of periapsis</param>
        /// <param name="M0">Mean anomaly at t = 0</param>
        /// <param name="m">Mass of the central body in Earth-masses</param>
        static kepler construct(f64 e, f64 a, f64 lp, f64 M0, f64 m);

        f64 a() const;
        f64 b() const;
        f64 lp() const;

        f64 rp() const;
        f64 ra() const;

        mat::vec2d periapsis() const;
        mat::vec2d apoapsis() const;

        mat::vec2d position(u64 t) const;
        mat::vec2d position_from_anomaly(f64 E) const;

        mat::ellipd to_ellipse() const;
    };

    // Tag to identify root entities
    struct orbit_root { };

    struct orbit_node {
        f32 mass = 0;
        f32 r_soi = 0;
        entt::entity parent = entt::null;
        mat::vec2d dv;
        std::array<entt::entity, 16> children = {
            entt::null, entt::null, entt::null, entt::null, entt::null, entt::null, entt::null, entt::null,
            entt::null, entt::null, entt::null, entt::null, entt::null, entt::null, entt::null, entt::null,
        };
    };

}
