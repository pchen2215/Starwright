#ifndef __ORBIT_COMPONENT_H
#define __ORBIT_COMPONENT_H

// Same-directory headers
#include "move_component.h"

// Other-directory headers
#include "common/math/vec2.h"

struct orbit_component {
    move_component move;
    vec2 delta_v;
    float mass = 0;
    uint32 num_satellites = 0;
};

struct orbit_component2 {
    vec2 delta_v;
    float mass = 0;
    uint32 num_satellites = 0;
};

#endif
