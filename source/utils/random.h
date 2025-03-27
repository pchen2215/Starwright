#ifndef RANDOM_H
#define RANDOM_H

#include <random>

inline double randf() {
    return rand() / RAND_MAX;
}

#endif
