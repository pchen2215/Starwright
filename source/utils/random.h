#ifndef RANDOM_H
#define RANDOM_H

#include <random>

inline long double randf() {
    return ((long double)rand() / (long double)RAND_MAX);
}

#endif
