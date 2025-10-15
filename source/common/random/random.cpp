#include "random.h"

// Shared Mersenne Twister engine
static rng::engine_t ENGINE;

// Shared generators
rng::generator<std::uniform_int_distribution<uint64>> rng::rand(true);
rng::generator<std::uniform_real_distribution<double>> rng::randf(true);

void rng::initialize(seed_t seed) { ENGINE.seed(seed); }
bool rng::chance(double c) { return c >= 1.0 ? true : randf() < c; }
std::mt19937_64& rng::get_engine() { return ENGINE; }
