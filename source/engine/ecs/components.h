#ifndef __ECS_COMPONENTS_H
#define __ECS_COMPONENTS_H

#include "defs.h"
#include "core/math/ellip.h"

namespace detail {

    template <typename T, u32 N>
    constexpr std::array<T, N> init_arr(const T& val) {
        std::array<T, N> arr;
        arr.fill(val);
        return arr;
    }

}

namespace ecs::cmp {

// ================================================================================================
// COMPONENTS

    /// 
    /// TODO:
    /// Currently all components must be defined here in order for the compile-time component list
    /// to work. Instead, it would be nice for the component list framework to exist here while
    /// letting component declarations/definitions to exist elsewhere.
    /// I don't like having specific component defs live here because the engine code should not
    /// require awareness of simulation-side data.
    /// 

    struct name {
        std::string val;
    };

    struct radius {
        f64 val = 0;
    };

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

    struct star_system {
        std::vector<eid> stars;
        std::vector<eid> bodies;
        std::vector<eid> spacecraft;
    };

    struct motion {
        mat::vec2d pos;
        mat::vec2d vel;

        constexpr void apply() { pos += vel; }
    };

    struct orbit_root {
        eid id = NULL_ENT;
    };

    struct orbit_node {
        eid id = NULL_ENT;
        f32 mass = 0;
        f32 r_soi = 0;
        eid parent = NULL_ENT;
        mat::vec2d dv;
        std::array<eid, 16> children = ::detail::init_arr<eid, 16>(NULL_ENT);
    };

    // not used yet
    struct attract {
        eid id = NULL_ENT;
        eid attractor = NULL_ENT;
    };

// ================================================================================================
// COMPONENT TYPE LIST

    using type_list = std::tuple<name, radius, kepler, star_system,
                                 motion,
                                 orbit_root, orbit_node>;

// ================================================================================================
// UTILITY

    namespace detail {

        template <typename T, typename Tuple>
        struct index;

        template <typename T, typename... Ts>
        struct index<T, std::tuple<T, Ts...>> {
            static constexpr u16 val = 0;
        };

        template <typename T, typename U, typename... Ts>
        struct index<T, std::tuple<U, Ts...>> {
            static constexpr u16 val = 1 + index<T, std::tuple<Ts...>>::val;
        };

    }

    // # of components
    inline constexpr u16 COUNT = std::tuple_size<type_list>::value;

    template <typename T>
    inline constexpr u16 ID = detail::index<T, type_list>::val;

}

#endif
