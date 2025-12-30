#ifndef __TEMPO_H
#define __TEMPO_H

// External headers
#include <chrono>

namespace tempo {

    /// <summary>
    /// Finds the duration of time that has elapsed since a given time point, in
    /// nanoseconds.
    /// </summary>
    /// <param name="tp">The time point to check against.</param>
    /// <returns>The duration that has elapsed since the time point.</returns>
    inline std::chrono::nanoseconds time_since(std::chrono::steady_clock::time_point tp) {
        return std::chrono::steady_clock::now() - tp;
    }

}

#endif
