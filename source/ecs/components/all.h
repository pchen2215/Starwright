#ifndef __ALL_COMPONENTS_H
#define __ALL_COMPONENTS_H

#include "move.h"

namespace ecs::cmp {

    // Max # of components
    inline constexpr u16 MAX_COUNT = 64;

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
    using type_list = std::tuple<move, int, float, double, std::string>;

    // # of components
    inline constexpr u16 COUNT = std::tuple_size<type_list>::value;
    static_assert(COUNT <= MAX_COUNT);

    template <typename T>
    inline constexpr u16 ID = detail::index<T, type_list>::val;

}

#endif
