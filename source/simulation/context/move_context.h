#ifndef __MOVE_CONTEXT_H
#define __MOVE_CONTEXT_H

// Other-directory headers
#include "common/data_structures/index_map.h"
#include "simulation/components/move_component.h"
#include "simulation/id.h"

struct move_ctx {
    ds::index_map<move_ID, move_cmp>& components;
};

#endif
