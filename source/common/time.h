#ifndef __TIME_H
#define __TIME_H

#include <chrono>

// Returns the nanoseconds that have passed since the given time point
inline std::chrono::nanoseconds ns_since(std::chrono::steady_clock::time_point tp) {
    return std::chrono::steady_clock::now() - tp;
}

#endif
