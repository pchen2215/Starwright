#ifndef __RANDOM_H
#define __RANDOM_H

#include <random>

/// <summary>
/// Generates a random floating-point value between 0 and 1.
/// </summary>
/// <returns>A double in the range [0.0, 1.0].</returns>
inline double randf() {
    return (double)rand() / RAND_MAX;
}

#endif
