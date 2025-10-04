#ifndef __ORBIT_CONTEXT_H
#define __ORBIT_CONTEXT_H

// Other-directory headers
#include "common/math/vec2.h"

namespace ctx {

    struct orbit_context {
        vec2 delta_v;
        float mass = 0;
        uint32 num_satellites = 0;
    };

}

#endif
