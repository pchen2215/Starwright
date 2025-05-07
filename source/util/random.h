#ifndef RANDOM_H
#define RANDOM_H

#include <random>

inline double randf() {
    return (double)rand() / RAND_MAX;
}

#endif
