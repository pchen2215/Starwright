#ifndef __EFFECT_SYSTEM_H
#define __EFFECT_SYSTEM_H

// Same-directory headers
#include "modules/all.h"

// Forward declarations
class Simulation;

class EffectSystem {
public:
    EffectSystem() = delete;
    EffectSystem(Simulation& simulation);

private:
    Simulation& _simulation;
};

#endif
