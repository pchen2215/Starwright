#ifndef __MOVE_MODULE_INCLUDE_H
#define __MOVE_MODULE_INCLUDE_H

// Other-directory headers
#include "common/id.h"
#include "utils/spatial/vec2.h"

using move_ID = ID;
struct move_state { vec2 position; vec2 velocity; };

enum move_object_type { NONE, SYSTEM, STAR, PLANET, SPACECRAFT };
struct move_object {
    const move_object_type type = NONE;
    const ID id = id::null;
};

#endif
