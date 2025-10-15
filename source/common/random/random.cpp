#include "random.h"

auto rng::rand = rng::generator<std::uniform_int_distribution<uint64>>();
auto rng::randf = rng::generator<std::uniform_real_distribution<double>>();

void rng::initialize(seed_t seed) {
    rand.seed(seed);
    randf.seed(seed);
}

bool rng::chance(double c) { return c >= 1.0 ? true : randf() < c; }
