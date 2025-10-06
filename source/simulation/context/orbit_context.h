#ifndef __ORBIT_CONTEXT_H
#define __ORBIT_CONTEXT_H

// Other-directory headers
#include "simulation/components/orbit_move_component.h"

struct orbit_ctx {
    std::vector<orbit_move_cmp>& components;
    const std::vector<size_t>& chunks;
};

#endif
