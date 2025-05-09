#ifndef __RANDOM_H
#define __RANDOM_H

#include <random>

/**
 * @returns A random double in the range [0.0, 1.0].
 **/
inline double randf() {
    return (double)rand() / RAND_MAX;
}

#endif
