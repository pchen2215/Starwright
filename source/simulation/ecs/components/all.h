#ifndef __ALL_COMPONENTS_H
#define __ALL_COMPONENTS_H

#include "move.h"

namespace cmp {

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
    using type_list = std::tuple<move>;

    // # of components
    inline constexpr u16 COUNT = std::tuple_size<type_list>::value;

    template <typename T>
    constexpr u16 id = detail::index<T, type_list>::val;

}

#endif
