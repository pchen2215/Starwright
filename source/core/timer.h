#pragma once
#include <chrono>

namespace timer {

    using tp = std::chrono::steady_clock::time_point;
    using ns = i64;

    inline tp now() {
        return std::chrono::steady_clock::now();
    }

    inline ns elapsed(tp from, tp to) {
        return (to - from).count();
    }

    inline ns elapsed_since(tp tp) {
        return elapsed(tp, now());
    }

}
