#ifndef __RANDOM_H
#define __RANDOM_H

#include <random>

/// <summary>
/// Generates a random floating-point value between 0 and 1.
/// </summary>
/// <returns>A double in the range [0.0, 1.0].</returns>
inline double randf() { return (double)rand() / RAND_MAX; }

/// <summary>
/// Generates true or false based on a percentage chance.
/// </summary>
/// <param name="c">The percentage chance to return true.</param>
/// <returns>true or false based on the provided probability.</returns>
inline bool chance(double c) { return c >= 1.0 ? true : randf() < c; }

#endif
