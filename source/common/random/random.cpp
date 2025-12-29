#include "random.h"

static random::engine shared_engine(std::time(nullptr));

bool random::chance(double c) { return chance(c, shared_engine); }

bool random::chance(double c, engine& e) {
    c = std::clamp(c, 0.0, 1.0);
    return e.randf() < c;
}
