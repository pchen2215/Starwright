#ifndef __ORBIT_STATE_H
#define __ORBIT_STATE_H

// Same-directory headers
#include "move_state.h"

// Other-directory headers
#include "common/math/vec2.h"

namespace comp {

    struct orbit_state {
        move_state move;
        vec2 delta_v;
        float mass = 0;
        uint32 num_satellites = 0;
    };

    struct orbit_state2 {
        vec2 delta_v;
        float mass = 0;
        uint32 num_satellites = 0;
    };

}

#endif
