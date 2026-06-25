#ifndef __ECS_COMPONENTS_H
#define __ECS_COMPONENTS_H

#include "defs.h"
#include "common/math/ellipse.h"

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

    struct name {
        std::string val;
    };

    struct radius {
        f64 val = 0;
    };

    // Used for drawing orbits and initial body generation
    struct kepler {
        f64 e = 0; // eccentricity
        f64 a = 0; // semi-major axis
        f64 lp = 0; // longitude of periapsis

        f64 rp() const;
        f64 ra() const;

        mat::vec2d periapsis(mat::vec2d c) const;
        mat::vec2d apoapsis(mat::vec2d c) const;

        mat::vec2d vel_p(f64 m) const;
        mat::vec2d vel_a(f64 m) const;

        ellipse to_ellipse(mat::vec2d c) const;
    };

    struct star_system {
        std::vector<eid> stars;
        std::vector<eid> bodies;
        std::vector<eid> spacecraft;
    };

    struct stationary {
        mat::vec2d pos;
    };

    struct movable {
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

// ================================================================================================
// COMPONENT TYPE LIST

    using type_list = std::tuple<name, radius, kepler, star_system,
                                 stationary, movable,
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
