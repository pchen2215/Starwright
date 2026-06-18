#ifndef __ECS_COMPONENTS_H
#define __ECS_COMPONENTS_H

#include "defs.h"

namespace ecs::cmp {

// ================================================================================================
// COMPONENTS
    
    struct move {
        mat::vec2d position;
        mat::vec2d velocity;

        constexpr void apply() { position += velocity; }
    };

    struct gbody {
        double mass; // mass in Earth-masses
        float r_soi; // radius gravitational influence in AU
        eid parent;
        eid children[16];
    };

    struct attract {
        eid attractor;
    };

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

    // List of component types
    using type_list = std::tuple<move, gbody, attract>;

    // # of components
    inline constexpr u16 COUNT = std::tuple_size<type_list>::value;

    template <typename T>
    inline constexpr u16 ID = detail::index<T, type_list>::val;

}

#endif
