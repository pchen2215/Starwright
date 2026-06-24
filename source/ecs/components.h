#ifndef __ECS_COMPONENTS_H
#define __ECS_COMPONENTS_H

#include "defs.h"
#include "common/math/ellipse.h"

namespace ecs::cmp {

// ================================================================================================
// COMPONENTS

    struct name {
        std::string val;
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

    struct gbody {
        f64 mass = 0; // mass in Earth-masses
        f32 r_soi = 0; // radius gravitational influence in AU
        eid parent = NULL_ENT;
        std::array<eid, 16> children = []() {
            std::array<eid, 16> arr;
            arr.fill(NULL_ENT);
            return arr;
        }();
    };

    struct attract {
        eid attractor = NULL_ENT;
    };

    // temp
    struct radius {
        f64 val = 0;
    };

    // temp
    struct draw_orbit {
        ellipse path; // in units AU
    };

// ================================================================================================
// COMPONENT TYPE LIST

    using type_list = std::tuple<name, star_system, stationary, movable, gbody, attract>;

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
